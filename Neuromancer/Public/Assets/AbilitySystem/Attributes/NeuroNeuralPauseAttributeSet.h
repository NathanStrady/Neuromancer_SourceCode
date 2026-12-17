// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Assets/AbilitySystem/Attributes/NeuroBaseAttributeSet.h"
#include "NeuroNeuralPauseAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroNeuralPauseAttributeSet : public UNeuroBaseAttributeSet
{
	GENERATED_BODY()
	
public:
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UNeuroNeuralPauseAttributeSet, ActionPoint)
	float GetActionPoint() const;
	
	GAMEPLAYATTRIBUTE_VALUE_INITTER(ActionPoint)
	void SetActionPoint(float InActionPoint) const;
	
	ATTRIBUTE_ACCESSORS_BASIC(UNeuroNeuralPauseAttributeSet, MaxActionPoint)
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
protected:
	UNeuroNeuralPauseAttributeSet();
	
	UPROPERTY(BlueprintReadOnly, Category=NeuralPauseAttributes)
	FGameplayAttributeData ActionPoint; 
	
	UPROPERTY(BlueprintReadOnly, Category=NeuralPauseAttributes)
	FGameplayAttributeData MaxActionPoint;

	
	
};
