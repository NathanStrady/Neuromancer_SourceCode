// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseHackableActor.h"
#include "Assets/NeuralPause/Hackable.h"
#include "DummyTarget.generated.h"

class UNeuroHealthSet;

UCLASS()
class NEUROMANCER_API ADummyTarget : public ABaseHackableActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADummyTarget(const FObjectInitializer& ObjectInitializer);

protected:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Ability)
	TObjectPtr<UNeuroHealthSet> NeuroHealthSet;
	
	virtual void BeginPlay() override;
};
