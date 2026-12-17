// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NeuroMovementComponent.generated.h"

class UAbilitySystemComponent;
class UNeuroMovementSet;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
	
public:
	virtual float GetMaxSpeed() const override;
	void InitializeWithAbilitySystem(const UAbilitySystemComponent* InASC);
	
protected:
	UPROPERTY()
	TWeakObjectPtr<const UNeuroMovementSet> MovementSet;
};
