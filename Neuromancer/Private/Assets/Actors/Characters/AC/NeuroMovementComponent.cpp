// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Actors/Characters/AC/NeuroMovementComponent.h"

#include "AbilitySystemComponent.h"
#include "Assets/AbilitySystem/Attributes/NeuroMovementSet.h"


float UNeuroMovementComponent::GetMaxSpeed() const
{
	const float Base = Super::GetMaxSpeed();
	
	if (MovementSet.IsValid())
	{
		return Base * MovementSet->GetMovementSpeedMultiplier();
	}
	return Base;
}

void UNeuroMovementComponent::InitializeWithAbilitySystem(const UAbilitySystemComponent* InASC)
{
	if (!InASC) return;
	MovementSet = InASC->GetSet<UNeuroMovementSet>();
}
