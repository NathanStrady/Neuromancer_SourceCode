// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/StateMachines/NeuroBaseStateMachine.h"
#include "GameplayTagContainer.h"
#include "NeuroLogChannel.h"
#include "Assets/StateMachines/NeuroBaseState.h"

UNeuroBaseStateMachine::UNeuroBaseStateMachine(FObjectInitializer const& ObjectInitializer) : Super(ObjectInitializer)
{

}

void UNeuroBaseStateMachine::Initialize(UObject* InInstigator)
{
	Instigator = InInstigator;
	for (UNeuroBaseState* State : States)
	{
		State->InitializeState(this);
	}
}

void UNeuroBaseStateMachine::Activate()
{
	InternalStateMachineActivation();
}

void UNeuroBaseStateMachine::Deactivate()
{
	InternalStateMachineDeactivation();
}

UNeuroBaseState* UNeuroBaseStateMachine::RequestTransition(FGameplayTag NewStateTag) const
{
	if (!CurrentState->CanTransitionTo(NewStateTag))
	{
		return nullptr;
	}
	
	UNeuroBaseState* NewState = FindStateByTag(NewStateTag);
	if (!NewState)
	{
		return nullptr;
	}
	
	CurrentState->SwitchState(NewState);
	OnStateChanged.Broadcast(NewStateTag);
	return NewState;
}

UNeuroBaseState* UNeuroBaseStateMachine::FindStateByTag(const FGameplayTag& Tag) const
{
	for (UNeuroBaseState* State : States)
	{
		if (State && State->GetStateTag().MatchesTagExact(Tag))
		{
			return State;
		}
	}
	return nullptr;
}

void UNeuroBaseStateMachine::InternalStateMachineActivation()
{
	UNeuroBaseState* InitialState = FindStateByTag(InitialStateTag);
	FGameplayTag ActualStateTag = InitialStateTag;

	if (!InitialState)
	{
		UE_LOG(LogNeuroNeuralPause, Error, TEXT("Initialize: Unknown starting state, fallback to the first one in the state array %s"), *InitialStateTag.ToString());

		if (!States.IsEmpty())
		{
			InitialState = States[0];
			ActualStateTag = InitialState->GetStateTag();
		}
	}

	if (!InitialState)
	{
		UE_LOG(LogNeuroNeuralPause, Error, TEXT("Initialize: No states registered at all, aborting start"));
		return;
	}

	CurrentState = InitialState;
	OnStateChanged.Broadcast(ActualStateTag);
	CurrentState->OnEnter();
	
	NativeOnStateMachineActivated();
}

void UNeuroBaseStateMachine::InternalStateMachineDeactivation()
{
	if (CurrentState)
	{
		CurrentState->OnExit();
	}

	CurrentState = nullptr;
	NativeOnStateMachineDeactivated();
}

void UNeuroBaseStateMachine::NativeOnStateMachineActivated()
{
	OnStateMachineActivated.Broadcast();
	K2_OnStateMachinedActivated();
}

void UNeuroBaseStateMachine::NativeOnStateMachineDeactivated()
{
	OnStateMachineDeactivated.Broadcast();
	K2_OnStateMachineDeactivated();
}



