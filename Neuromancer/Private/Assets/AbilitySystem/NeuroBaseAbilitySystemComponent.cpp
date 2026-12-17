// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/NeuroBaseAbilitySystemComponent.h"

#include "Assets/AbilitySystem/NeuroAbilitySet.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"

void UNeuroBaseAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items)
	{
		if (AbilitySpec.Ability && (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag)))
		{
			InputPressedSpecHandle.AddUnique(AbilitySpec.Handle);
			InputHeldSpecHandle.AddUnique(AbilitySpec.Handle);
		}
	}
}

void UNeuroBaseAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items)
	{
		if (AbilitySpec.Ability && (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag)))
		{
			InputReleasedSpecHandle.AddUnique(AbilitySpec.Handle);
			InputHeldSpecHandle.Remove(AbilitySpec.Handle);
		}
	}
}

void UNeuroBaseAbilitySystemComponent::ProcessAbilityInput(const float DeltaTime, const bool bGamePaused)
{
	TArray<FGameplayAbilitySpecHandle> AbilitiesToActivate;
	TArray<FGameplayAbilitySpecHandle> AbilitiesToCancel;
	
	// Hold
	for (const FGameplayAbilitySpecHandle& SpecHandle : InputHeldSpecHandle)
	{
		if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle))
		{
			if (AbilitySpec->Ability && !AbilitySpec->IsActive())
			{
				const UNeuroBaseGameplayAbility* AbilityCDO = Cast<UNeuroBaseGameplayAbility>(AbilitySpec->Ability);
				if (AbilityCDO && AbilityCDO->GetActivationPolicy() == EBaseAbilityActivationPolicy::WhileInputActive)
				{
					AbilitiesToActivate.AddUnique(SpecHandle);
				}
			}
		}
	}
	
	// Press
	for (const FGameplayAbilitySpecHandle& SpecHandle : InputPressedSpecHandle)
	{
		if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle))
		{
			
			if (AbilitySpec->Ability)
			{
				const UNeuroBaseGameplayAbility* AbilityCDO =
					Cast<UNeuroBaseGameplayAbility>(AbilitySpec->Ability);
			
				if (!AbilityCDO)
					continue;
				
				if (AbilityCDO->GetActivationPolicy() == EBaseAbilityActivationPolicy::OnInputTriggered)
				{
					AbilitySpec->InputPressed = true;
					if (AbilityCDO->IsCancellableOnSecondPress() && AbilitySpec->IsActive())
					{
						AbilitiesToCancel.AddUnique(SpecHandle);
					} else
					{
						if (AbilitySpec->IsActive())
						{
							AbilitySpecInputPressed(*AbilitySpec);
						} else
						{
							AbilitiesToActivate.AddUnique(SpecHandle);
						}
					}
				}
			}
		}
	}
	
	// Cancel Abilities
	for (FGameplayAbilitySpecHandle& SpecHandle : AbilitiesToCancel)
	{
		CancelAbilityHandle(SpecHandle);
	}
	
	// Activate Abilities
	for (FGameplayAbilitySpecHandle& SpecHandle : AbilitiesToActivate)
	{
		TryActivateAbility(SpecHandle);
	}
	
	// Release
	for (const FGameplayAbilitySpecHandle& SpecHandle : InputReleasedSpecHandle)
	{
		if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle))
		{
			if (AbilitySpec->Ability)
			{
				AbilitySpec->InputPressed = false;
				if (AbilitySpec->IsActive())
				{
					AbilitySpecInputReleased(*AbilitySpec);
				}
			}
		}
	}
	
	InputPressedSpecHandle.Reset();
	InputReleasedSpecHandle.Reset();
}
