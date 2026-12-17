// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Assets/AbilitySystem/Attributes/NeuroBaseAttributeSet.h"
#include "NeuroHealthSet.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroHealthSet : public UNeuroBaseAttributeSet
{
	GENERATED_BODY()
	
public:
	UNeuroHealthSet();
	
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(UNeuroHealthSet, Health)
	float GetHealth() const;
	
	GAMEPLAYATTRIBUTE_VALUE_INITTER(Health)
	void SetHealth(float InHealth) const;
		
	ATTRIBUTE_ACCESSORS_BASIC(UNeuroHealthSet, MaxHealth)
	ATTRIBUTE_ACCESSORS_BASIC(UNeuroHealthSet, Damage)
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
protected:
	UPROPERTY(BlueprintReadOnly, Category="Heatlh")
	FGameplayAttributeData Health; 
	
	UPROPERTY(BlueprintReadOnly, Category="Heatlh")
	FGameplayAttributeData MaxHealth; 
	
	UPROPERTY(BlueprintReadOnly, Category="Health", Meta=(HideFromModifiers, AllowPrivateAccess=true))
	FGameplayAttributeData Healing;
	
	// Upcoming Damage
	UPROPERTY(BlueprintReadOnly, Category="Health", Meta=(HideFromModifiers, AllowPrivateAccess=true))
	FGameplayAttributeData Damage;
	
};
