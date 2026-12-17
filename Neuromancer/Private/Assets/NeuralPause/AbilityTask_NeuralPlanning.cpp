// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/NeuralPause/AbilityTask_NeuralPlanning.h"

#include "AssetSelection.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Assets/StateMachines/NeuroBaseStateMachine.h"

UAbilityTask_NeuralPlanning::UAbilityTask_NeuralPlanning(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

UAbilityTask_NeuralPlanning* UAbilityTask_NeuralPlanning::CreateNeuralPlanningTaskAndWait(
	UGameplayAbility* OwningAbility)
{
	UAbilityTask_NeuralPlanning* NewTask =
	NewAbilityTask<UAbilityTask_NeuralPlanning>(OwningAbility);
	
	if (!NewTask)
	{
		return nullptr;
	}
	
	return NewTask;
}

void UAbilityTask_NeuralPlanning::ExternalCancel()
{
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnNeuralPlanningTaskCancelled.Broadcast();
	}
	
	CurrentPlannedAction = FNeuralPlannedAction();
	if (UNeuralPauseManagerComponent* Manager = GetNeuralManagerComponent())
	{
		if (UNeuroBaseStateMachine* ManagerPhase = Manager->GetManagerPhase())
		{
			Manager->OnPlanningCompleted.RemoveAll(this);
			Manager->OnPlanningCancelled.RemoveAll(this);
			ManagerPhase->Deactivate();
		}
	}
	
	Super::ExternalCancel();
}

void UAbilityTask_NeuralPlanning::Activate()
{
	Super::Activate();
	CurrentPlannedAction = FNeuralPlannedAction();

	UNeuralPauseManagerComponent* Manager = GetNeuralManagerComponent();
	if (!Manager)
	{
		EndTask();
		return;
	}
	
	if (UNeuroBaseStateMachine* ManagerPhase = Manager->GetManagerPhase())
	{
		Manager->OnPlanningCompleted.AddDynamic(this, &UAbilityTask_NeuralPlanning::HandlePlanningCompleted);
		Manager->OnPlanningCancelled.AddDynamic(this, &UAbilityTask_NeuralPlanning::HandlePlanningCancelled);
		ManagerPhase->Activate();
	}
}

void UAbilityTask_NeuralPlanning::HandlePlanningCompleted(const TScriptInterface<IHackable>& InActor,
	const FGameplayAbilitySpecHandle& InAbility)
{
	if (InAbility.IsValid() && IsValid(InActor.GetObject()))
	{
		CurrentPlannedAction.TargetActor = InActor;
		CurrentPlannedAction.AbilityToUse = InAbility;
	}
	
	OnNeuralPlanningTaskCompleted.Broadcast(CurrentPlannedAction);
}

void UAbilityTask_NeuralPlanning::HandlePlanningCancelled()
{
	ExternalCancel();
}

void UAbilityTask_NeuralPlanning::OnDestroy(bool bInOwnerFinished)
{
	CurrentPlannedAction = FNeuralPlannedAction();
	if (UNeuralPauseManagerComponent* Manager = GetNeuralManagerComponent())
	{
		if (UNeuroBaseStateMachine* ManagerPhase = Manager->GetManagerPhase())
		{
			Manager->OnPlanningCompleted.RemoveAll(this);
			Manager->OnPlanningCancelled.RemoveAll(this);
			ManagerPhase->Deactivate();
		}
	}
	Super::OnDestroy(bInOwnerFinished);
}
