// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/NeuralPause/NeuroAbilityButton.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Assets/UI/Widget/NeuralPause/NeuroAbilityListEntry.h"


void UNeuroAbilityButton::SetAbilitySpec(const FAbilityEntry& Entry)
{
	AbilitySpecHandle = Entry.AbilityHandle;
	UpdateText(FText::FromName(Entry.AbilityName));
}

void UNeuroAbilityButton::OnButtonClicked()
{
	if (ANeuroCharacter* Character = Cast<ANeuroCharacter>(GetOwningPlayerPawn()))
	{
		if (UNeuralPauseManagerComponent* Manager = Character->NeuroNeuralPauseManagerComponent){
			Manager->SetCurrentAbilitySpecHandle(AbilitySpecHandle);
			Manager->ConfirmSelectedAbility();
		}
	}
	
	Super::OnButtonClicked();
}

void UNeuroAbilityButton::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	if (UNeuroAbilityListEntry* AbilityListEntry = Cast<UNeuroAbilityListEntry>(ListItemObject))
	{
		SetAbilitySpec(AbilityListEntry->AbilityEntry);
	}
}
