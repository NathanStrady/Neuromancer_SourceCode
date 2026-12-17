// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Abilities/GameplayAbility_RangedWeapon.h"

#include "NeuroBaseGameplayTags.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Assets/Inventory/NeuroInventoryItemInstance.h"
#include "Assets/Physics/NeuroCollisionChannel.h"
#include "Assets/Weapons/BaseWeapon.h"
#include "Assets/Weapons/NeuroRangedWeaponInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "Globals/Macro.h"

UNeuroRangedWeaponInstance* UGameplayAbility_RangedWeapon::GetWeaponInstance() const
{
	return CastChecked<UNeuroRangedWeaponInstance>(GetAssociatedEquipment(), ECastCheckedType::NullAllowed);
}

bool UGameplayAbility_RangedWeapon::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                                       const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
                                                       const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	bool bResult = Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
	
	if (bResult)
	{
		if (!GetWeaponInstance())
		{
			UE_LOG(LogTemp, Error, TEXT("Can't load Weapon Instance."))
		}
	}
	
	return bResult;
}

void UGameplayAbility_RangedWeapon::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

FHitResult UGameplayAbility_RangedWeapon::WeaponTrace(const FVector& StartTrace, const FVector& EndTrace,
                                                      FHitResult& OutHitResult) const
{
	FHitResult HitResult; 
	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(WeaponTrace), true, GetAvatarActorFromActorInfo());
	const ECollisionChannel TraceChannel = DetermineTraceChannel(TraceParams, false);
	
	if (bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, StartTrace, EndTrace, TraceChannel, TraceParams))
	{
		LINE(GetWorld(), StartTrace, EndTrace, FColor::Green);
	} else
	{
		LINE(GetWorld(), StartTrace, EndTrace, FColor::Red);
	}
	
	OutHitResult = HitResult;
	return HitResult;
}

FHitResult UGameplayAbility_RangedWeapon::DoSingleBulletTrace(const FVector& StartTrace, const FVector& EndTrace,
	FHitResult& OutHitResult) const
{
	OutHitResult = WeaponTrace(StartTrace, EndTrace, OutHitResult);
	return OutHitResult;
}

ECollisionChannel UGameplayAbility_RangedWeapon::DetermineTraceChannel(FCollisionQueryParams& TraceParams,
                                                                       bool bIsSimulated) const
{
	return NEURO_TRACE_CHANNEL_WEAPON;
}

void UGameplayAbility_RangedWeapon::StartRangedWeaponTargeting()
{
	check(CurrentActorInfo);
	
	UAbilitySystemComponent* MyAbilityComponent = CurrentActorInfo->AbilitySystemComponent.Get();
	check(MyAbilityComponent);

	TArray<FHitResult> FoundHits;
	PerformLocalTargeting(FoundHits);
	
	UNeuroRangedWeaponInstance* WeaponData = GetWeaponInstance();
	check(WeaponData);
	WeaponData->UpdateFiringTime();
	
	// Handle hit results
	for (FHitResult& HitResult : FoundHits)
	{
		OnBulletHit(HitResult);
	}
}

bool UGameplayAbility_RangedWeapon::CanFire() const
{
	UNeuroRangedWeaponInstance* WeaponData = GetWeaponInstance();
	check(WeaponData)
	return WeaponData->GetTimeSinceLastFiredWith() >= WeaponData->GetFireRate();
}

void UGameplayAbility_RangedWeapon::PerformLocalTargeting(TArray<FHitResult>& OutHits) const
{
	UNeuroRangedWeaponInstance* WeaponData = GetWeaponInstance();
	if (!WeaponData)
		return;
	
	const FTransform MuzzleTransform = GetMuzzleTransform();
	
	FRangedWeaponFiringInput InputData;
	InputData.WeaponData = WeaponData;
	InputData.StartTrace = MuzzleTransform.GetLocation();
	InputData.AimDir = MuzzleTransform.GetRotation().GetForwardVector();
	InputData.EndAim = InputData.StartTrace + InputData.AimDir * WeaponData->GetFireRange();
	
	TraceBulletsInCartridge(InputData, OutHits);
}

void UGameplayAbility_RangedWeapon::TraceBulletsInCartridge(const FRangedWeaponFiringInput& InputData,
	TArray<FHitResult>& OutHits) const
{
	//TODO : Add Spread logic for weapon with multiple bullets in cartridge
	UNeuroRangedWeaponInstance* WeaponData = InputData.WeaponData;
	check(WeaponData);
	
	FHitResult Impact;
	DoSingleBulletTrace(InputData.StartTrace, InputData.EndAim, Impact);
	OutHits.Add(Impact);
}

FTransform UGameplayAbility_RangedWeapon::GetMuzzleTransform() const
{
	APawn* const AvatarPawn = Cast<APawn>(GetAvatarActorFromActorInfo());
	check(AvatarPawn);
	
	FTransform TargetingTransform(AvatarPawn->GetActorRotation(), AvatarPawn->GetActorLocation());
	const UNeuroRangedWeaponInstance* WeaponData = GetWeaponInstance();
	if (!WeaponData)
		return TargetingTransform;

	ABaseWeapon* ActorWeapon = Cast<ABaseWeapon>(WeaponData->FindSpawnedActorByClass(ABaseWeapon::StaticClass()));
	if (!ActorWeapon)
		return TargetingTransform;

	USkeletalMeshComponent* WeaponMesh = ActorWeapon->GetMesh();
	if (!WeaponMesh)
		return TargetingTransform;

	const FName MuzzleSocket = ActorWeapon->GetMuzzleSocketName();
	if (WeaponMesh->DoesSocketExist(MuzzleSocket))
	{
		TargetingTransform = WeaponMesh->GetSocketTransform(MuzzleSocket);
	}

	return TargetingTransform;
}

void UGameplayAbility_RangedWeapon::OnBulletHit(const FHitResult& HitResult)
{
	K2_OnBulletHit(HitResult);
}

void UGameplayAbility_RangedWeapon::StartReloading()
{
	Reload();
}

bool UGameplayAbility_RangedWeapon::CanReload() const
{
	UNeuroRangedWeaponInstance* WeaponData = GetWeaponInstance();
	check(WeaponData);
	int32 SpareAmmo = WeaponData->GetSpareAmmo();
	return SpareAmmo > 0;
}

void UGameplayAbility_RangedWeapon::Reload() const
{
	UNeuroRangedWeaponInstance* WeaponData = GetWeaponInstance();
	check(WeaponData);
	
	UNeuroInventoryItemInstance* WeaponItemInstance = Cast<UNeuroInventoryItemInstance>(WeaponData->GetInstigator());
	check(WeaponItemInstance)
	
	int32 MagazineSize = WeaponData->GetMagazineSize();
	int32 MagazineAmmo = WeaponData->GetMagazineAmmo();
	int32 SpareAmmo = WeaponData->GetSpareAmmo();
	const int32 NewMagazineAmmo = FMath::Min(MagazineSize, SpareAmmo);
	const int32 MagazineDelta = NewMagazineAmmo - MagazineAmmo;
	
	WeaponItemInstance->AddStatTag(BaseGameplayTags::Stat_MagazineAmmo, MagazineDelta);
	WeaponItemInstance->RemoveStatTag(BaseGameplayTags::Stat_SpareAmmo, NewMagazineAmmo);
}



