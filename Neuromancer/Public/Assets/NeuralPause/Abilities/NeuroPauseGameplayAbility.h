// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/NeuroPauseAbilitySystemComponent.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "NeuroPauseGameplayAbility.generated.h"

class UNeuroPauseAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroPauseGameplayAbility : public UNeuroBaseGameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category=NeuroPauseGameplayAbility)
	UNeuroPauseAbilitySystemComponent* GetNeuroPauseAbilitySystemComponent() const { return Cast<UNeuroPauseAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo()); }

	UFUNCTION(BlueprintPure, Category=NeuroPauseGameplayAbility)
	FNeuralPlannedAction GetCurrentNeuralPlannedAction() const { return GetNeuroPauseAbilitySystemComponent()->GetCurrentPlannedAction(); }
	
	UFUNCTION(BlueprintPure, Category=PauseAbility)
	AActor* GetTargetActor() const { return GetNeuroPauseAbilitySystemComponent()->GetCurrentPlannedAction().GetTargetActor(); }
	
	UFUNCTION(BlueprintPure, Category=PauseAbility)
	FGameplayAbilitySpecHandle GetAbilityToUse() const { return GetNeuroPauseAbilitySystemComponent()->GetCurrentPlannedAction().GetAbilityToUse(); }
	
	UFUNCTION(BlueprintPure, Category="PauseAbility|Cost")
	float GetCostAtLevel(const int32 Lvl = 1) const { return Cost.GetValueAtLevel(Lvl); }
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=NeuroPauseGameplayAbility)	
	FScalableFloat Cost;
	
};
