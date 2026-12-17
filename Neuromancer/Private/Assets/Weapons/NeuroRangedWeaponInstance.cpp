// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Weapons/NeuroRangedWeaponInstance.h"

#include "Assets/Inventory/NeuroInventoryItemInstance.h"
#include "Assets/Weapons/BaseWeapon.h"
#include "Components/SkeletalMeshComponent.h"

void UNeuroRangedWeaponInstance::OnEquipped()
{
	Super::OnEquipped();
	
	UWorld* World = GetWorld();
	check(World);
	TimeLastEquipped = World->GetTimeSeconds();
}

void UNeuroRangedWeaponInstance::OnUnequipped()
{
	Super::OnUnequipped();
}

void UNeuroRangedWeaponInstance::UpdateFiringTime()
{
	UWorld* World = GetWorld();
	check(World);
	TimeLastFired = World->GetTimeSeconds();
}

float UNeuroRangedWeaponInstance::GetTimeSinceLastFiredWith() const
{
	UWorld* World = GetWorld();
	check(World);
	const double WorldTime = World->GetTimeSeconds();
	double Result = WorldTime - TimeLastEquipped; 
	if (TimeLastFired > 0.0)
	{
		const double TimeSinceFired = WorldTime - TimeLastFired;
		Result =  FMath::Min(Result, TimeSinceFired);;
	}
	return Result;
}

