// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/GameplayEffect/Execution/NeuroSelfDestructExecution.h"
#include "AbilitySystemComponent.h"

void UNeuroSelfDestructExecution::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	if (!TargetASC)
		return;

	if (AActor* TargetActor = TargetASC->GetAvatarActor())
	{
		TargetActor->Destroy();
	}
}
