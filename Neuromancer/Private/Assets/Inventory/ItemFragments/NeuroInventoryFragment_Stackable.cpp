// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Inventory/ItemFragments/NeuroInventoryFragment_Stackable.h"

#include "NeuroBaseGameplayTags.h"

UNeuroInventoryFragment_Stackable::UNeuroInventoryFragment_Stackable()
{
	MaxStackCount = 1;
}

void UNeuroInventoryFragment_Stackable::OnInstanceCreated(UNeuroInventoryItemInstance* Instance)
{
	FGameplayTag GameplayTag = BaseGameplayTags::Stat_MaxStackCount;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, MaxStackCount);
}
