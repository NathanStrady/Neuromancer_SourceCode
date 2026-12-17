// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/StateMachines/NeuroBaseState.h"
#include "NeuroNeuralState.generated.h"

class UNeuralPauseManagerComponent;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroNeuralState : public UNeuroBaseState
{
	GENERATED_BODY()

public:
	UNeuralPauseManagerComponent* GetNeuralManager() const;
	
	virtual void HandleConfirmInput() {};
	virtual void HandleBackInput() {};
	virtual void HandleNextTargetInput() {};
	virtual void HandlePrevTargetInput() {};

};
