// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Inventory/NeuroQuickbarComponent.h"

#include "Assets/AbilitySystem/NeuroAbilitySet.h"
#include "Assets/AbilitySystem/NeuroBaseAbilitySystemComponent.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Assets/Equipments/NeuroEquipmentDefinition.h"
#include "Assets/Equipments/NeuroEquipmentManagerComponent.h"
#include "Assets/Inventory/ItemFragments/NeuroInventoryFragment_EquippableItem.h"
#include "Assets/Weapons/NeuroRangedWeaponInstance.h"
#include "Engine/Engine.h"
#include "Globals/Macro.h"


UNeuroQuickbarComponent::UNeuroQuickbarComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// Called when the game starts
void UNeuroQuickbarComponent::BeginPlay()
{
	if (Slots.Num() < NumSlots)
	{
		Slots.AddDefaulted(NumSlots - Slots.Num());
	}
	
	Super::BeginPlay();
	
	UNeuroBaseAbilitySystemComponent* ASC = Cast<ANeuroCharacter>(GetOwner())->NeuroAbilitySystemComponent;
	if (!ASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%hs] No ASC found on owner %s"), __FUNCTION__, *GetOwner()->GetName());
		return;
	}
	
	for (const UNeuroAbilitySet* Ability : AbilitiesToGrant)
	{
		if (Ability)
		{
			Ability->GiveToAbilitySystem(ASC, nullptr, this);
		}
	}
}

void UNeuroQuickbarComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (EquippedItem)
	{
		if (UNeuroRangedWeaponInstance* RangedWeaponInstance = Cast<UNeuroRangedWeaponInstance>(EquippedItem))
		{
			SLOGF_KEY(1, FColor::Green, "Clip: %d / %d | Reserve: %d",
				RangedWeaponInstance->GetMagazineAmmo(),
				RangedWeaponInstance->GetMagazineSize(),
				RangedWeaponInstance->GetSpareAmmo()
			);
		}
	}
}

void UNeuroQuickbarComponent::SetActiveSlotIndex(int32 InActiveSlotIndex)
{
	if (Slots.IsValidIndex(InActiveSlotIndex) && InActiveSlotIndex != ActiveSlotIndex)
	{
		UnEquipItemInSlot();
		ActiveSlotIndex = InActiveSlotIndex;
		EquipItemInSlot();
	}
}

void UNeuroQuickbarComponent::AddItemToSlot(int32 InSlotIndex, UNeuroInventoryItemInstance* ItemInstance)
{
	if (!ItemInstance || !Slots.IsValidIndex(InSlotIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%hs] Invalid call - ItemInstance: %s, SlotIndex: %d (Slots num: %d)"),
		  __FUNCTION__,
		  ItemInstance ? TEXT("Valid") : TEXT("Null"),
		  InSlotIndex,
		  Slots.Num());
		return;
	}
	
	if (Slots[InSlotIndex] == nullptr)
	{
		Slots[InSlotIndex] = ItemInstance;
	}
}

UNeuroInventoryItemInstance* UNeuroQuickbarComponent::RemoveItemFromSlot(int32 InSlotIndex)
{
	UNeuroInventoryItemInstance* Result = nullptr;
	if (InSlotIndex == ActiveSlotIndex)
	{
		UnEquipItemInSlot();
		ActiveSlotIndex = -1;
	} 
	
	if (Slots.IsValidIndex(InSlotIndex))
	{
		Result = Slots[InSlotIndex];
		if (Result)
		{
			Slots[InSlotIndex] = nullptr;
		}
	}
	
	return Result;
}

void UNeuroQuickbarComponent::EquipItemNextSlot()
{
	check(NumSlots > 0);
	
	if (ActiveSlotIndex == -1)
		return SetActiveSlotIndex(0);
	
	int32 NextIndex = (ActiveSlotIndex + 1) % NumSlots;
	SetActiveSlotIndex(NextIndex);
}

void UNeuroQuickbarComponent::EquipItemPrevSlot()
{
	check(NumSlots > 0);
	
	if (ActiveSlotIndex == -1)
		return SetActiveSlotIndex(0);
	
	int32 NextIndex = (ActiveSlotIndex - 1 + NumSlots) % NumSlots;
	SetActiveSlotIndex(NextIndex);
}

void UNeuroQuickbarComponent::EquipItemInSlot()
{
	check(Slots.IsValidIndex(ActiveSlotIndex))
	check(EquippedItem == nullptr);
	
	if (UNeuroInventoryItemInstance* SlotItem = Slots[ActiveSlotIndex])
	{
		if (const UNeuroInventoryFragment_EquippableItem* Frag = SlotItem->FindFragmentByClass<UNeuroInventoryFragment_EquippableItem>())
		{
			TSubclassOf<UNeuroEquipmentDefinition> EquipDefClass = Frag->EquipmentDefinition;
			if (EquipDefClass)
			{
				if (UNeuroEquipmentManagerComponent* EquipmentManager = FindEquipmentManager())
				{
					EquippedItem = EquipmentManager->EquipItem(EquipDefClass);
					if (EquippedItem)
					{
						EquippedItem->SetInstigator(SlotItem);
					}
				}
			}
		}
	}
}

void UNeuroQuickbarComponent::UnEquipItemInSlot()
{
	if (EquippedItem)
	{
		if (UNeuroEquipmentManagerComponent* EquipmentManager = FindEquipmentManager())
		{
			EquipmentManager->UnEquipItem(EquippedItem);
		}
		EquippedItem = nullptr;
	}
}

UNeuroEquipmentManagerComponent* UNeuroQuickbarComponent::FindEquipmentManager() const
{
	if (AActor* Owner = GetOwner())
	{
		return Owner->FindComponentByClass<UNeuroEquipmentManagerComponent>();
	}
	return nullptr;
}


