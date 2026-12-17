// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroNeuralState.h"
#include "NeuroNeuralState_SelectAbility.generated.h"

class UNeuroNeuralPauseUIWidget;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroNeuralState_SelectAbility : public UNeuroNeuralState
{
	GENERATED_BODY()
	
public:
	virtual void OnEnter() override;
	virtual void OnExit() override;
	
	virtual void HandleBackInput() override;

};
