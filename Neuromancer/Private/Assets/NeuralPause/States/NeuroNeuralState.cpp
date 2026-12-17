// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/NeuralPause/States/NeuroNeuralState.h"

#include "NeuroBaseGameplayTags.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Assets/NeuralPause/States/NeuroNeuralPauseStateMachine.h"

UNeuralPauseManagerComponent* UNeuroNeuralState::GetNeuralManager() const
{
	return Cast<UNeuralPauseManagerComponent>(GetContext()->GetInstigator());
}


