
// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/NeuralPause/Abilities/NeuroGameplayAbility_NeuralPause.h"

#include "AbilitySystemComponent.h"
#include "NeuroBaseGameplayTags.h"
#include "Assets/AbilitySystem/NeuroPauseAbilitySystemComponent.h"
#include "Assets/NeuralPause/AbilityTask_NeuralPlanning.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Assets/NeuralPause/States/NeuroNeuralPauseStateMachine.h"
#include "Assets/UI/UINeuroExtension.h"
#include "Assets/UI/Widget/NeuroBaseActivableWidget.h"
#include "Manager/PC/NeuroPlayerController.h"

UNeuroGameplayAbility_NeuralPause::UNeuroGameplayAbility_NeuralPause(const FObjectInitializer& ObjectInitializer)
{
	bCancelOnSecondPress = true;
}

void UNeuroGameplayAbility_NeuralPause::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                                        const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                                        const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	if (ANeuroPlayerController* PC = Cast<ANeuroPlayerController>(ActorInfo->PlayerController))
	{
		PC->PushInputMappingContextLayer(FMappingContextLayer({BaseGameplayTags::IMC_NeuralPause}, true));
		ActiveNeuralPauseWidget = UUINeuroExtension::PushContentToLayer_ForPlayer(PC, BaseGameplayTags::UI_Layer_GameAndUi, NeuralPauseWidgetClass);
	}
}

void UNeuroGameplayAbility_NeuralPause::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	if (ANeuroPlayerController* PC = Cast<ANeuroPlayerController>(ActorInfo->PlayerController))
	{
		PC->PopInputMappingContextLayer();
		if (ActiveNeuralPauseWidget)
		{
			UUINeuroExtension::PopContentFromLayer_ForPlayer(PC, ActiveNeuralPauseWidget);
			ActiveNeuralPauseWidget = nullptr;
		}
	}
}

void UNeuroGameplayAbility_NeuralPause::GiveNeuralPauseAbilityTarget(const FNeuralPlannedAction& InNeuralPlannedAction)
{
	NeuralPlannedAction = InNeuralPlannedAction; 
	if (UNeuroPauseAbilitySystemComponent* ASC = Cast<UNeuroPauseAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo()))
	{
		ASC->SetCurrentPlannedAction(NeuralPlannedAction);
	}
}

void UNeuroGameplayAbility_NeuralPause::TriggerAbilityToTarget() const
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		const FGameplayAbilitySpecHandle SpecHandle = NeuralPlannedAction.GetAbilityToUse();
		
		if (!SpecHandle.IsValid())
		{
			return;
		}
		
		ASC->TryActivateAbility(SpecHandle);
	}
}




