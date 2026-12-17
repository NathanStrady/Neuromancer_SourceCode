// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/NeuralPause/NeuroNeuralAbilityList.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Assets/UI/Widget/NeuroBaseListView.h"
#include "Assets/UI/Widget/NeuralPause/NeuroAbilityListEntry.h"
#include "Components/SizeBox.h"

void UNeuroNeuralAbilityList::RefreshAbilities() const
{
	if (!AbilityListView)
	{
		return;
	}

	AbilityListView->RequestRefresh();
}

void UNeuroNeuralAbilityList::ClearAbilities()
{
	AbilityListView->ClearListItems();
	NativeCleanEntries();
}


void UNeuroNeuralAbilityList::NativeOnInitialized()
{
	Super::NativeOnInitialized();

}

void UNeuroNeuralAbilityList::NativeDestruct()
{
	AbilityListView->ClearListItems();
	Super::NativeDestruct();
}



void UNeuroNeuralAbilityList::NativeEntriesPopulated()
{
	RebuildEntries();
	AbilityListView->SetSelectedIndex(0);
}

void UNeuroNeuralAbilityList::NativeCleanEntries()
{
	RebuildEntries();
}

void UNeuroNeuralAbilityList::PopulateAbilities(TArray<FAbilityEntry>& InAbilitiesToShow)
{
	Entries.Reset();
	for (const FAbilityEntry& Ability : InAbilitiesToShow)
	{
		
		UNeuroAbilityListEntry* Entry = NewObject<UNeuroAbilityListEntry>(this);
		if (!Entry)
			return;
		
		Entry->AbilityEntry = Ability;
		Entries.Add(Entry);
	}
	
	if (Entries.Num() > 0)
	{
		NativeEntriesPopulated();
	}
}

void UNeuroNeuralAbilityList::RebuildEntries()
{
	if (!AbilityListView)
	{
		return;
	}

	AbilityListView->ClearListItems();

	for (UNeuroAbilityListEntry* Entry : Entries)
	{
		AbilityListView->AddItem(Entry);
	}

	AbilityListView->RequestRefresh();
}

void UNeuroNeuralAbilityList::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	SyncScrollBarStyle();
	SyncSizeBoxStyle();
}

void UNeuroNeuralAbilityList::SyncScrollBarStyle() const
{
	if (AbilityListView)
	{
		AbilityListView->SetScrollbarVisibility(ScrollbarVisibility);
	}

}

void UNeuroNeuralAbilityList::SyncSizeBoxStyle() const
{
	if (AbilityListSizeBox)
	{
		AbilityListSizeBox->SetWidthOverride(WidthOverride);
		AbilityListSizeBox->SetHeightOverride(HeightOverride);
	}
}




