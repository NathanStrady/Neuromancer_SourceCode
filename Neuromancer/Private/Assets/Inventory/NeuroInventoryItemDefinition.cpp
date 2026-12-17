// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Inventory/NeuroInventoryItemDefinition.h"

#include "Assets/Inventory/NeuroInventoryItemFragment.h"

UNeuroInventoryItemDefinition::UNeuroInventoryItemDefinition(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

const UNeuroInventoryItemFragment* UNeuroInventoryItemDefinition::FindFragmentByClass(
	TSubclassOf<UNeuroInventoryItemFragment> FragmentClass) const
{
	if (FragmentClass != nullptr)
	{
		for (UNeuroInventoryItemFragment* Fragment : Fragments)
		{
			if (Fragment && Fragment->IsA(FragmentClass))
			{
				return Fragment;
			}
		}
	}

	return nullptr;
}
