// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/GameplayEffect/Calculation/NeuroBaseCostCalculation.h"
#include "Assets/NeuralPause/Abilities/NeuroPauseGameplayAbility.h"

float UNeuroBaseCostCalculation::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const UNeuroPauseGameplayAbility* Ability = Cast<UNeuroPauseGameplayAbility>(Spec.GetContext().GetAbility());
	const int32 AbilityLvl = Spec.GetLevel();
	
	if (!Ability)
		return 0.f; 
	
	return Ability->GetCostAtLevel(AbilityLvl);
}
