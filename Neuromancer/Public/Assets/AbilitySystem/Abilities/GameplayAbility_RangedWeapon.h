// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Abilities/GameplayAbility_FromEquipment.h"
#include "GameplayAbility_RangedWeapon.generated.h"


class UNeuroRangedWeaponInstance;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UGameplayAbility_RangedWeapon : public UGameplayAbility_FromEquipment
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category="Ability|Ranged Weapon")
	UNeuroRangedWeaponInstance* GetWeaponInstance() const;
	
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
protected:
	struct FRangedWeaponFiringInput
	{
		FVector StartTrace;
		FVector EndAim;
		FVector AimDir;
		UNeuroRangedWeaponInstance* WeaponData = nullptr;
		
		FRangedWeaponFiringInput() : 
		StartTrace(ForceInitToZero), 
		EndAim(ForceInitToZero), 
		AimDir(ForceInitToZero) 
		{}
	};
	

	
#pragma region Shoot
	UFUNCTION(BlueprintCallable, Category="Ranged Weapon|Fire")
	void StartRangedWeaponTargeting();
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon|Fire")
	bool CanFire() const;
	
	void PerformLocalTargeting(OUT TArray<FHitResult>& OutHits) const;
	FHitResult WeaponTrace(const FVector& StartTrace, const FVector& EndTrace,  OUT FHitResult& OutHitResult) const;
	FHitResult DoSingleBulletTrace(const FVector& StartTrace, const FVector& EndTrace, OUT FHitResult& OutHitResult) const;
	virtual ECollisionChannel DetermineTraceChannel(FCollisionQueryParams& TraceParams, bool bIsSimulated) const;
	void TraceBulletsInCartridge(const FRangedWeaponFiringInput& InputData, OUT TArray<FHitResult>& OutHits) const;
	FTransform GetMuzzleTransform() const;
	
public:
	void OnBulletHit(const FHitResult& HitResult);
	
	UFUNCTION(BlueprintImplementableEvent, Category="Ranged Weapon|Shoot",  meta=(DisplayName="On Bullet Hit"))
	void K2_OnBulletHit(const FHitResult& HitResult);
#pragma endregion
	
#pragma region Reload 
	
protected:
	UFUNCTION(BlueprintCallable, Category="Ranged Weapon|Reload")
	void StartReloading();
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon|Reload")
	bool CanReload() const;
	
	void Reload() const;
#pragma endregion
	
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
