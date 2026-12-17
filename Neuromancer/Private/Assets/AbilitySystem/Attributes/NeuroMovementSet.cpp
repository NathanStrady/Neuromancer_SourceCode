// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Attributes/NeuroMovementSet.h"

UNeuroMovementSet::UNeuroMovementSet()
{
	MovementSpeedMultiplier.SetBaseValue(1.0f);
	MovementSpeedMultiplier.SetCurrentValue(1.0f);
}

void UNeuroMovementSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
}

void UNeuroMovementSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
}
