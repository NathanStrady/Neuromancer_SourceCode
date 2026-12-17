// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Abilities/BaseAbilityCost.h"
#include "GameplayTags.h"
#include "ScalableFloat.h"
#include "AbilityCost_ItemStack.generated.h"


class UNeuroBaseGameplayAbility;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UAbilityCost_ItemStack : public UBaseAbilityCost
{
	GENERATED_BODY()
	
public:
	UAbilityCost_ItemStack();
	
	virtual bool CheckCost(const UNeuroBaseGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const override;
	virtual void ApplyCost(const UNeuroBaseGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const override;
	virtual FGameplayTag GetCostTag() const override { return Tag; }
	virtual float GetCostQuantity(float AbilityLevel) const  override { return Quantity.Value; }
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag Tag;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FScalableFloat Quantity;
};
