// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Equipments/NeuroEquipmentInstance.h"

#include "AbilitySystemGlobals.h"
#include "NeuroBaseGameplayTags.h"
#include "Assets/Equipments/NeuroEquipmentDefinition.h"
#include "Assets/Weapons/BaseWeapon.h"
#include "Assets/Weapons/NeuroWeaponInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"

class ABaseWeapon;

TSubclassOf<UAnimInstance> FBaseAnimLayerSelectionSet::SelectAnimLayer() const
{
	return DefaultLayer;
}

void UNeuroWeaponInstance::OnEquipped()
{
	Super::OnEquipped();
}

void UNeuroWeaponInstance::OnUnequipped()
{
	Super::OnUnequipped();
}

APawn* UNeuroEquipmentInstance::GetTypedPawn(TSubclassOf<APawn> PawnType) const
{
	APawn* Result = nullptr;
	if (UClass* ActualPawnType = PawnType)
	{
		if (GetOuter()->IsA(ActualPawnType))
		{
			Result = Cast<APawn>(GetOuter());
		}
	}
	return Result;
}

UAbilitySystemComponent* UNeuroEquipmentInstance::GetOwnedASC() const
{
	APawn* Pawn = GetPawn();
	if (!Pawn)
		 return nullptr;
	
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Pawn);
	if (!ASC)
		return nullptr;
	
	return ASC;
}

void UNeuroEquipmentInstance::SetInstigator(UObject* InInstigator)
{
	Instigator = InInstigator;
	OnInstigatorUpdated();
}

void UNeuroEquipmentInstance::SpawnEquipmentActors(const TArray<FNeuroEquipmentActorToSpawn>& ActorsToSpawn)
{
	APawn* OwningPawn = Cast<APawn>(GetOuter());
	if (!OwningPawn)
		return;
	
	USceneComponent* AttachTarget = OwningPawn->GetRootComponent();
	if (ACharacter* Char = Cast<ACharacter>(OwningPawn))
		AttachTarget = Char->GetMesh();
	
	for (const FNeuroEquipmentActorToSpawn& SpawnInfo : ActorsToSpawn)
	{
		AActor* NewActor = GetWorld()->SpawnActorDeferred<AActor>(SpawnInfo.ActorToSpawn, FTransform::Identity, OwningPawn);
		if (!NewActor)
			continue;
		NewActor->FinishSpawning(FTransform::Identity, true);
		NewActor->AttachToComponent(AttachTarget, FAttachmentTransformRules::KeepRelativeTransform, SpawnInfo.AttachSocket);
		NewActor->SetActorRelativeTransform(SpawnInfo.AttachTransform);
		SpawnedActors.Add(NewActor);
	}
}

void UNeuroEquipmentInstance::DestroyEquipmentActors()
{
	for (AActor* Actor : SpawnedActors)
	{
		if (Actor)
		{
			Actor->Destroy();
		}
	}
}

AActor* UNeuroEquipmentInstance::FindSpawnedActorByClass(TSubclassOf<AActor> ActorClass) const
{
	if (SpawnedActors.Num() <= 0)
	{
		return nullptr;
	}
	
	for (AActor* Actor : SpawnedActors)
	{
		if (Actor && Actor->IsA(ActorClass))
		{
			return Actor;
		}
	}
	
	return nullptr; 
}

void UNeuroEquipmentInstance::OnEquipped()
{
	K2_OnEquipped();
}

void UNeuroEquipmentInstance::OnUnequipped()
{
	K2_OnUnequipped();
}

void UNeuroEquipmentInstance::OnInstigatorUpdated()
{
	K2_OnInstigatorUpdated();
}
