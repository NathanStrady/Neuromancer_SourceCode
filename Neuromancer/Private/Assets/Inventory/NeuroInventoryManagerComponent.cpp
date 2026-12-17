// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Inventory/NeuroInventoryManagerComponent.h"
#include "Assets/Inventory/NeuroInventoryItemDefinition.h"
#include "Assets/Inventory/NeuroInventoryItemInstance.h"
#include "Engine/Engine.h"
#include "NeuroBaseGameplayTags.h"


// Sets default values for this component's properties
UNeuroInventoryManagerComponent::UNeuroInventoryManagerComponent()
{

}

UNeuroInventoryItemInstance* UNeuroInventoryManagerComponent::AddItemInstanceByDef(
	TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount)
{
	if (FNeuroInventoryEntry* Entry = AddItemByDef(ItemDef, StackCount))
	{
		return Entry->ItemInstance; 
	}
	
	return nullptr;
}


bool UNeuroInventoryManagerComponent::CanAddItem() const
{
	for (const FNeuroInventoryEntry& Entry : CaseItems)
	{
		if (Entry.ItemInstance == nullptr)
		{
			return true;
		}
	}

	return false;
}

void UNeuroInventoryManagerComponent::AddItemToSlot(
	TSubclassOf<UNeuroInventoryItemDefinition> ItemDefinition)
{
	if (!ItemDefinition) return;
	
	for (FNeuroInventoryEntry& Entry : CaseItems)
	{
		if (Entry.ItemInstance == nullptr)
		{
			Entry.ItemInstance = UNeuroInventoryItemInstance::CreateItemInstance(this, ItemDefinition);
			return;
		}
	}
}

int32 UNeuroInventoryManagerComponent::StackIntoExistingItem(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef,
	int32 StackCount)
{
	if (!ItemDef || StackCount <= 0)
		return StackCount;
	
	FStackingResult StackingResult = FindExistingItemWithAvailableSpace(ItemDef, StackCount);
	if (!StackingResult.Entry || StackingResult.AvailableSpace <= 0) return StackCount;
	
	if (StackingResult.AvailableSpace >= StackCount)
	{
		StackingResult.Entry->StackCount += StackCount;
		return 0;
	}
	
	StackingResult.Entry->StackCount += StackingResult.AvailableSpace;
	return StackCount - StackingResult.AvailableSpace;
}

FStackingResult UNeuroInventoryManagerComponent::FindExistingItemWithAvailableSpace(
	TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount)
{
	if (!ItemDef || StackCount <= 0)
		return FStackingResult();
	
	for (FNeuroInventoryEntry& Entry : CaseItems)
	{
		if (!Entry.ItemInstance)
			continue;
		
		TSubclassOf<UNeuroInventoryItemDefinition> DefClass = Entry.ItemInstance->GetItemDefClass();
		if (!DefClass || DefClass != ItemDef)
			continue;
		
		int32 MaxStackCount = Entry.ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_MaxStackCount);
		if (MaxStackCount <= 0) continue;
		
		int32 AvailableSpace = MaxStackCount - Entry.StackCount;
		if (AvailableSpace <= 0)
			continue;
		
		return FStackingResult(&Entry, AvailableSpace);
	}
	
	return FStackingResult();
}

FNeuroInventoryEntry* UNeuroInventoryManagerComponent::CreateAndAddEntry(
	TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount)
{
	if (!ItemDef || StackCount <= 0)
		return nullptr;	
	
	
	UNeuroInventoryItemInstance* NewItemInstance = UNeuroInventoryItemInstance::CreateItemInstance(this, ItemDef); 
	if (!NewItemInstance)
		return nullptr;
	
	FNeuroInventoryEntry& Entry = CaseItems.AddDefaulted_GetRef();
	Entry.ItemInstance = NewItemInstance;
	Entry.StackCount = StackCount;
	
	return &Entry;
}


FNeuroInventoryEntry* UNeuroInventoryManagerComponent::AddItemByDef(
	TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount)
{
	if (!ItemDef || StackCount <= 0)
		return nullptr;
	
	int32 RemainingCount = StackIntoExistingItem(ItemDef, StackCount);
	if (RemainingCount <= 0) return nullptr;
	return CreateAndAddEntry(ItemDef, RemainingCount);
}


void UNeuroInventoryManagerComponent::OnItemPicked(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount)
{
	AddItemByDef(ItemDef, StackCount);
}



