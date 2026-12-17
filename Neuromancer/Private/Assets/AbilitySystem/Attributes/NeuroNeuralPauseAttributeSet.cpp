// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Attributes/NeuroNeuralPauseAttributeSet.h"

#include "GameplayEffectExtension.h"


UNeuroNeuralPauseAttributeSet::UNeuroNeuralPauseAttributeSet()
{
	ActionPoint = 10;
	MaxActionPoint = 10;
}

float UNeuroNeuralPauseAttributeSet::GetActionPoint() const
{
	return FMath::Max(ActionPoint.GetCurrentValue(), 0.f);
}

void UNeuroNeuralPauseAttributeSet::SetActionPoint(float InActionPoint) const
{
	if (UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent(); ensure(ASC))
	{
		ASC->SetNumericAttributeBase(GetActionPointAttribute(), InActionPoint);
	}
}

void UNeuroNeuralPauseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	if (Attribute == GetActionPointAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxActionPoint());
	}
}

void UNeuroNeuralPauseAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	if (Data.EvaluatedData.Attribute == GetActionPointAttribute())
	{
		SetActionPoint(GetActionPoint());
	}
}
