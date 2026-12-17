// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Attributes/NeuroHealthSet.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffectExtension.h"
#include "NeuroBaseGameplayTags.h"

UNeuroHealthSet::UNeuroHealthSet()
{
	Health = 100.f;
	MaxHealth = 100.f;
}

float UNeuroHealthSet::GetHealth() const
{
	return FMath::Max(Health.GetCurrentValue(), 0.f);
}

void UNeuroHealthSet::SetHealth(float InHealth) const
{
	if (UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent(); ensure(ASC))
	{
		ASC->SetNumericAttributeBase(GetHealthAttribute(), InHealth);
	}
}

void UNeuroHealthSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
}

void UNeuroHealthSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(GetHealth());
	} else if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		const float NewHealth = FMath::Clamp(GetHealth() - GetDamage(), 0.f, GetMaxHealth());
		SetHealth(NewHealth);
		SetDamage(0.0f);
	}
    
}

void UNeuroHealthSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);
	
	if (Attribute == GetHealthAttribute() && NewValue <= 0.f)
	{
w		FGameplayTagContainer DeathTagContainer;
		DeathTagContainer.AddTag(BaseGameplayTags::GameplayAbility_Death);
		GetOwningAbilitySystemComponent()->TryActivateAbilitiesByTag(DeathTagContainer);
	}
}
