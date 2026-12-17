// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "Assets/NeuralPause/AbilityTask_NeuralPlanning.h"
#include "NeuroGameplayAbility_NeuralPause.generated.h"


struct FNeuralPlannedAction;
class UNeuroBaseActivableWidget;

UCLASS()
class NEUROMANCER_API UNeuroGameplayAbility_NeuralPause : public UNeuroBaseGameplayAbility
{
	GENERATED_BODY()
	
	UNeuroGameplayAbility_NeuralPause(const FObjectInitializer& ObjectInitializer);
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Neural Pause|UI")
	TSubclassOf<UNeuroBaseActivableWidget> NeuralPauseWidgetClass;
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UFUNCTION(BlueprintCallable, Category = "Neural Pause")
	void GiveNeuralPauseAbilityTarget(const FNeuralPlannedAction& InNeuralPlannedAction);
	
	UFUNCTION(BlueprintCallable, Category = "Neural Pause")
	void TriggerAbilityToTarget() const;
	

private:
	UPROPERTY()
	TObjectPtr<UNeuroBaseActivableWidget> ActiveNeuralPauseWidget;
	
	UPROPERTY() 
	FNeuralPlannedAction NeuralPlannedAction;
};
