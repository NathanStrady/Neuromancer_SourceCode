// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/NeuroAbilitySet.h"

#include "AbilitySystemComponent.h"

void FNeuroAbilitySet_GrantedHandles::AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle)
{
	if (Handle.IsValid())
	{
		AbilitySpecHandles.Add(Handle);	
	}
}

void FNeuroAbilitySet_GrantedHandles::AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle)
{
	if (Handle.IsValid())
	{
		GameplayEffectHandles.Add(Handle);
	}
}

void FNeuroAbilitySet_GrantedHandles::AddAttributeSet(UAttributeSet* Set)
{
	GrantedAttributeSets.Add(Set);
}

void FNeuroAbilitySet_GrantedHandles::TakeFromAbilitySystem(UNeuroBaseAbilitySystemComponent* NeuroASC)
{
	check(NeuroASC)
	
	for (const FGameplayAbilitySpecHandle& AbilityHandle : AbilitySpecHandles)
	{
		if (AbilityHandle.IsValid())
		{
			NeuroASC->ClearAbility(AbilityHandle);
		}
	}
	
	for (const FActiveGameplayEffectHandle& GameplayEffectHandle : GameplayEffectHandles)
	{
		if (GameplayEffectHandle.IsValid())
		{
			NeuroASC->RemoveActiveGameplayEffect(GameplayEffectHandle);
		}
	}
	
	for (UAttributeSet* Set : GrantedAttributeSets)
	{
		NeuroASC->RemoveSpawnedAttribute(Set);
	}
	
	AbilitySpecHandles.Reset();
	GameplayEffectHandles.Reset();
	GrantedAttributeSets.Reset();
}

UNeuroAbilitySet::UNeuroAbilitySet(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UNeuroAbilitySet::GiveToAbilitySystem(UAbilitySystemComponent* ASC, FNeuroAbilitySet_GrantedHandles* OutGrantedHandles, UObject* SourceObject) const
{
	check(ASC)
	
	for (int32 AbilityIndex = 0; AbilityIndex < GrantedGameplayAbilities.Num(); AbilityIndex++)
	{
		FNeuroBaseAbilitySet_GameplayAbility AbilityToGrant = GrantedGameplayAbilities[AbilityIndex];
		
		if (!IsValid(AbilityToGrant.Ability)) continue;
		
		UNeuroBaseGameplayAbility* CDO = AbilityToGrant.Ability->GetDefaultObject<UNeuroBaseGameplayAbility>();
		FGameplayAbilitySpec AbilitySpec(CDO, AbilityToGrant.AbilityLevel);
		AbilitySpec.SourceObject = SourceObject;
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilityToGrant.InputTag);
		const FGameplayAbilitySpecHandle AbilitySpecHandle = ASC->GiveAbility(AbilitySpec);
		
		if (OutGrantedHandles)
		{
			OutGrantedHandles->AddAbilitySpecHandle(AbilitySpecHandle);
		}
		
		if (CDO->GetActivationPolicy() == EBaseAbilityActivationPolicy::AutoActivate)
		{
			ASC->TryActivateAbility(AbilitySpecHandle);
		}
	}
}
