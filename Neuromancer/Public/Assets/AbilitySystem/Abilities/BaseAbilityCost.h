// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "UObject/Object.h"
#include "BaseAbilityCost.generated.h"

class UNeuroBaseGameplayAbility;
/**
 * 
 */
UCLASS(DefaultToInstanced, EditInlineNew, Abstract)
class NEUROMANCER_API UBaseAbilityCost : public UObject
{
	GENERATED_BODY()
	
public:
	virtual bool CheckCost(const UNeuroBaseGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const { return true; }
	virtual void ApplyCost(const UNeuroBaseGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const { return; }
	
	bool ShouldOnlyApplyCostOnHit() const { return bOnlyApplyCostOnHit; }
	
	UFUNCTION(BlueprintPure, Category = "Cost")
	virtual FGameplayTag GetCostTag() const { return FGameplayTag(); }

	UFUNCTION(BlueprintPure, Category = "Cost")
	virtual float GetCostQuantity(float AbilityLevel) const { return 0.f; }
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bOnlyApplyCostOnHit;
};
