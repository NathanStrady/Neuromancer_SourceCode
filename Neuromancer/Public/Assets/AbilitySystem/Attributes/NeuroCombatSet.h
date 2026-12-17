// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Assets/AbilitySystem/Attributes/NeuroBaseAttributeSet.h"
#include "NeuroCombatSet.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroCombatSet : public UNeuroBaseAttributeSet
{
	GENERATED_BODY()
	
public:
	UNeuroCombatSet();
	
	ATTRIBUTE_ACCESSORS_BASIC(UNeuroCombatSet, BaseDamage)
	ATTRIBUTE_ACCESSORS_BASIC(UNeuroCombatSet, BaseHeal)
	
private:
	UPROPERTY(BlueprintReadOnly, Category=Combat, meta=(AllowPrivateAccess=true))
	FGameplayAttributeData BaseDamage;
	
	UPROPERTY(BlueprintReadOnly, Category=Combat, meta=(AllowPrivateAccess=true))
	FGameplayAttributeData BaseHeal;
};
