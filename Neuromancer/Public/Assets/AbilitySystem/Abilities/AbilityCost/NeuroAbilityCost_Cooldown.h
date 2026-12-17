// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Abilities/BaseAbilityCost.h"
#include "NeuroAbilityCost_Cooldown.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroAbilityCost_Cooldown : public UBaseAbilityCost
{
	GENERATED_BODY()
	
public:
	UNeuroAbilityCost_Cooldown();
	
	virtual bool CheckCost(const UNeuroBaseGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const override;
	virtual void ApplyCost(const UNeuroBaseGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const override;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag Tag;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FScalableFloat CooldownLength;
};
