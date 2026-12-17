// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/NeuroBaseAbilitySystemComponent.h"
#include "Assets/NeuralPause/AbilityTask_NeuralPlanning.h"
#include "NeuroPauseAbilitySystemComponent.generated.h"


/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroPauseAbilitySystemComponent : public UNeuroBaseAbilitySystemComponent
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category=PauseAbility)
	FNeuralPlannedAction GetCurrentPlannedAction() const { return CurrentPlannedAction; }
	
	UFUNCTION(BlueprintCallable, Category=PauseAbility)
	void SetCurrentPlannedAction(const FNeuralPlannedAction& InPlannedAction) { CurrentPlannedAction = InPlannedAction; }
	
private:
	FNeuralPlannedAction CurrentPlannedAction;
	
};
