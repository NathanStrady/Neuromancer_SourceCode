// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"

#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Manager/PC/NeuroPlayerController.h"

UNeuroBaseGameplayAbility::UNeuroBaseGameplayAbility(const FObjectInitializer& InitializerModule)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

ANeuroPlayerController* UNeuroBaseGameplayAbility::GetPlayerControllerFromActorInfo() const
{
	return CurrentActorInfo ? Cast<ANeuroPlayerController>(CurrentActorInfo->PlayerController.Get()) : nullptr;
}

ANeuroCharacter* UNeuroBaseGameplayAbility::GetControllerFromActorInfo() const
{
	return CurrentActorInfo ? Cast<ANeuroCharacter>(CurrentActorInfo->AvatarActor.Get()) : nullptr;
}

void UNeuroBaseGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UNeuroBaseGameplayAbility::CheckCost(const FGameplayAbilitySpecHandle Handle,
                                          const FGameplayAbilityActorInfo* ActorInfo, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CheckCost(Handle, ActorInfo, OptionalRelevantTags) || !ActorInfo)
		return false;
	
	for (const TObjectPtr<UBaseAbilityCost>& AdditionnalCost : AdditionalCosts)
	{
		if (AdditionnalCost)
		{
			if (!AdditionnalCost->CheckCost(this, Handle, ActorInfo))
			{
				return false;
			}
		}
	}
	
	return true;
}

void UNeuroBaseGameplayAbility::ApplyCost(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	Super::ApplyCost(Handle, ActorInfo, ActivationInfo);
	
	for (const TObjectPtr<UBaseAbilityCost>& AdditionnalCost : AdditionalCosts)
	{
		if (AdditionnalCost)
		{
			AdditionnalCost->ApplyCost(this, Handle, ActorInfo);
		}
	}
	
}
