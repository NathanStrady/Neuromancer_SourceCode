// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/NeuralPause/States/NeuroNeuralPauseStateMachine.h"

#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"

UNeuralPauseManagerComponent* UNeuroNeuralPauseStateMachine::GetNeuralPauseManagerComponent() const
{
	UObject* Inst = GetInstigator();
	if (!Inst)
		return nullptr;
	
	return Cast<UNeuralPauseManagerComponent>(Inst);
}

void UNeuroNeuralPauseStateMachine::NativeOnStateMachineDeactivated()
{
	if (UNeuralPauseManagerComponent* Inst = GetNeuralPauseManagerComponent())
		Inst->CleanPlanning();
	
	Super::NativeOnStateMachineDeactivated();
}

