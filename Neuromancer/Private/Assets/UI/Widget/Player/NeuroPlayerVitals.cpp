// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/Player/NeuroPlayerVitals.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Assets/AbilitySystem/Attributes/NeuroBaseAttributeSet.h"
#include "Assets/AbilitySystem/Attributes/NeuroHealthSet.h"
#include "Assets/AbilitySystem/Attributes/NeuroNeuralPauseAttributeSet.h"
#include "Components/ProgressBar.h"

void UNeuroPlayerVitals::UpdateHealthPercent() const
{
	float HealthPercent = Health / MaxHealth;
	HealthBar->SetPercent(HealthPercent);
}

void UNeuroPlayerVitals::UpdateActionPointPercent() const
{
	float ActionPointPercent = ActionPoint / MaxActionPoint;
	ActionPointBar->SetPercent(ActionPointPercent);
}

void UNeuroPlayerVitals::NativeConstruct()
{
	Super::NativeConstruct();

	const AActor* Player = Cast<AActor>(GetOwningPlayerPawn());
	if (!Player)
	{
		return;
	}

	CachedASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Player);
	if (!CachedASC.IsValid())
	{
		return;
	}
	UAbilitySystemComponent* ASC = CachedASC.Get();
	
	Health = ASC->GetNumericAttribute(UNeuroHealthSet::GetHealthAttribute());
	MaxHealth = ASC->GetNumericAttribute(UNeuroHealthSet::GetMaxHealthAttribute());
	ActionPoint = ASC->GetNumericAttribute(UNeuroNeuralPauseAttributeSet::GetActionPointAttribute());
	MaxActionPoint = ASC->GetNumericAttribute(UNeuroNeuralPauseAttributeSet::GetMaxActionPointAttribute());
	UpdateHealthPercent();
	UpdateActionPointPercent();
	
	ASC->GetGameplayAttributeValueChangeDelegate(UNeuroHealthSet::GetHealthAttribute())
		.AddUObject(this, &UNeuroPlayerVitals::HandleHealthChanged);
	ASC->GetGameplayAttributeValueChangeDelegate(UNeuroNeuralPauseAttributeSet::GetActionPointAttribute())
		.AddUObject(this, &UNeuroPlayerVitals::HandleActionPointChanged);
	
	Super::NativeConstruct();
}

void UNeuroPlayerVitals::NativeDestruct()
{
	if (CachedASC.IsValid())
	{
		CachedASC->GetGameplayAttributeValueChangeDelegate(UNeuroHealthSet::GetHealthAttribute()).RemoveAll(this);
		CachedASC->GetGameplayAttributeValueChangeDelegate(UNeuroHealthSet::GetMaxHealthAttribute()).RemoveAll(this);
		CachedASC->GetGameplayAttributeValueChangeDelegate(UNeuroNeuralPauseAttributeSet::GetActionPointAttribute()).RemoveAll(this);
		CachedASC->GetGameplayAttributeValueChangeDelegate(UNeuroNeuralPauseAttributeSet::GetMaxActionPointAttribute()).RemoveAll(this);
	}
	Super::NativeDestruct();
}

void UNeuroPlayerVitals::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
	Health = Data.NewValue;
	UpdateHealthPercent();
}


void UNeuroPlayerVitals::HandleActionPointChanged(const FOnAttributeChangeData& Data)
{
	ActionPoint = Data.NewValue;
	UpdateActionPointPercent();
}

