// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "Assets/UI/Widget/NeuralPause/NeuroTargetMarker.h"
#include "UObject/Interface.h"
#include "Hackable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UHackable : public UInterface
{
	GENERATED_BODY()
};


class NEUROMANCER_API IHackable
{
	GENERATED_BODY()

public:
	virtual FGameplayTagContainer GetSupportedHackTags() const = 0;
	
	virtual UNeuroTargetMarker* GetTargetMarker() = 0;  
	
	virtual void SetTargetMarkerVisible(bool bVisible) = 0;
	
};
