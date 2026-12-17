// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Inventory/NeuroInventoryItemInstance.h"

#include "Assets/Inventory/NeuroInventoryItemFragment.h"

void UNeuroInventoryItemInstance::InitializeFromDefinition()
{
	UNeuroInventoryItemDefinition* DefCDO = GetItemDef();
	if (!DefCDO)
		return;
	
	for (UNeuroInventoryItemFragment* Frag : DefCDO->Fragments)
	{
		if (Frag)
		{
			Frag->OnInstanceCreated(this);
		}
	}
}

void UNeuroInventoryItemInstance::InitInstance(TSubclassOf<UNeuroInventoryItemDefinition> InitItemDef)
{
	ItemDef = InitItemDef;
	InitializeFromDefinition();
}

UNeuroInventoryItemDefinition* UNeuroInventoryItemInstance::GetItemDef() const
{
	if (!ItemDef) return nullptr;
	const UNeuroInventoryItemDefinition* DefCDO = GetDefault<UNeuroInventoryItemDefinition>(ItemDef);
	return const_cast<UNeuroInventoryItemDefinition*>(DefCDO);
}

TSubclassOf<UNeuroInventoryItemDefinition> UNeuroInventoryItemInstance::GetItemDefClass() const
{
	return ItemDef;
}

UNeuroInventoryItemInstance* UNeuroInventoryItemInstance::CreateItemInstance(UObject* Outer,
                                                                             TSubclassOf<UNeuroInventoryItemDefinition> InItemDef)
{
	if (!InItemDef) return nullptr;
	
	if (!Outer) return nullptr;
	
	UNeuroInventoryItemInstance* ItemInstancePtr = NewObject<UNeuroInventoryItemInstance>(Outer);
	ItemInstancePtr->ItemDef = InItemDef;
	ItemInstancePtr->InitInstance(InItemDef);
	
	return ItemInstancePtr;
}

void UNeuroInventoryItemInstance::AddStatTag(const FGameplayTag& Tag, float StackCount)
{
	if (!Tag.IsValid() || StackCount <= 0) return;
	
	float& TagValue = StatTags.FindOrAdd(Tag);
	TagValue += StackCount;
}

void UNeuroInventoryItemInstance::RemoveStatTag(const FGameplayTag& Tag, float StackCount)
{
	if (!Tag.IsValid() || StackCount <= 0) return;
	
	float* Ptr = StatTags.Find(Tag);
	if (!Ptr)
		return;
	
	*Ptr -= StackCount;
}

float UNeuroInventoryItemInstance::GetStatTagStack(const FGameplayTag& Tag) const
{
	if (!StatTags.Contains(Tag))
		return 0;
	return *StatTags.Find(Tag);
}

const UNeuroInventoryItemFragment* UNeuroInventoryItemInstance::FindFragmentByClass(
	TSubclassOf<UNeuroInventoryItemFragment> FragmentClass) const
{
	if (!ItemDef || FragmentClass == nullptr) return nullptr;
	return GetDefault<UNeuroInventoryItemDefinition>(ItemDef)->FindFragmentByClass(FragmentClass);
}
