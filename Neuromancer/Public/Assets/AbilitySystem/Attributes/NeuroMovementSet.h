// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Assets/AbilitySystem/Attributes/NeuroBaseAttributeSet.h"
#include "NeuroMovementSet.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroMovementSet : public UNeuroBaseAttributeSet
{
	GENERATED_BODY()
	
public:
	UNeuroMovementSet();
	
	ATTRIBUTE_ACCESSORS_BASIC(UNeuroMovementSet, MovementSpeedMultiplier)
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	
private:
	UPROPERTY(BlueprintReadOnly, Category = "Movement", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData MovementSpeedMultiplier;
	
};
