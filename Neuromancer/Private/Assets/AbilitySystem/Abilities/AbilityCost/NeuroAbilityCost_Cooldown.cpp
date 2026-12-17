// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Abilities/AbilityCost/NeuroAbilityCost_Cooldown.h"

UNeuroAbilityCost_Cooldown::UNeuroAbilityCost_Cooldown()
{
}

bool UNeuroAbilityCost_Cooldown::CheckCost(const UNeuroBaseGameplayAbility* Ability,
                                           const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const
{
	return Super::CheckCost(Ability, Handle, AbilityInfo);
}

void UNeuroAbilityCost_Cooldown::ApplyCost(const UNeuroBaseGameplayAbility* Ability,
                                                 const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const
{
	Super::ApplyCost(Ability, Handle, AbilityInfo);
}
