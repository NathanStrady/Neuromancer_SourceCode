// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/StateMachines/NeuroBaseStateMachine.h"
#include "NeuroNeuralPauseStateMachine.generated.h"

class UNeuralPauseManagerComponent;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroNeuralPauseStateMachine : public UNeuroBaseStateMachine
{
	GENERATED_BODY()
	
public:
	UNeuralPauseManagerComponent* GetNeuralPauseManagerComponent() const;
	
protected:
	virtual void NativeOnStateMachineDeactivated() override;
	
};
