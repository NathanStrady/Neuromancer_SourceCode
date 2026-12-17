// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroNeuralState.h"
#include "NeuroNeuralState_SelectTarget.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroNeuralState_SelectTarget : public UNeuroNeuralState
{
	GENERATED_BODY()
	
public:
	virtual void OnEnter() override;
	virtual void OnExit() override;
	
	virtual void HandleConfirmInput() override;
	virtual void HandleBackInput() override;
	virtual void HandleNextTargetInput() override;
	virtual void HandlePrevTargetInput() override;


};
