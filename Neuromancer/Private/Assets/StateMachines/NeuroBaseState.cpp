// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/StateMachines/NeuroBaseState.h"

#include "NeuroLogChannel.h"

void UNeuroBaseState::OnEnter()
{
	K2_OnEnter();
}

void UNeuroBaseState::OnExit()
{
	K2_OnExit();
}

void UNeuroBaseState::InitializeState(UNeuroBaseStateMachine* InContext)
{
	Context = InContext;
}

bool UNeuroBaseState::CanTransitionTo(FGameplayTag& To) const
{
	return IsTransitionAllowed(To);
}

void UNeuroBaseState::SwitchState(UNeuroBaseState* NewState)
{
	if (!NewState)
		return;
	
	OnExit();
	Context->SetCurrentState(NewState);
	NewState->OnEnter();
}

bool UNeuroBaseState::IsTransitionAllowed(FGameplayTag& To) const
{
	UE_LOG(LogTemp, Warning, TEXT("IsTransitionAllowed on %s: testing %s against [%s]"),
		*GetClass()->GetName(), *To.ToString(), *AllowedTransitions.ToStringSimple());
	return AllowedTransitions.HasTag(To);
}



