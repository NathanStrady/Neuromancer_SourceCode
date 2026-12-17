// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Abilities/AbilityCost/AbilityCost_ItemStack.h"

#include "Assets/AbilitySystem/Abilities/GameplayAbility_FromEquipment.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "Assets/Inventory/NeuroInventoryItemInstance.h"

UAbilityCost_ItemStack::UAbilityCost_ItemStack()
{
	Quantity.SetValue(1.f); 
}

bool UAbilityCost_ItemStack::CheckCost(const UNeuroBaseGameplayAbility* Ability,
	const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* AbilityInfo) const
{
	const UGameplayAbility_FromEquipment* EquipmentAbility = Cast<const UGameplayAbility_FromEquipment>(Ability);  
	
	if (!EquipmentAbility)
		return false;
	int32 AbilityLevel = Ability->GetAbilityLevel(Handle, AbilityInfo);
	const int32 NumStack = FMath::TruncToInt(Quantity.GetValueAtLevel(AbilityLevel));
	UNeuroInventoryItemInstance* ItemInstance = EquipmentAbility->GetAssociatedItem();
	if (!ItemInstance)
		return false;
	
	const int32 CurrentStacks = ItemInstance->GetStatTagStack(Tag);
	return CurrentStacks >= NumStack;
}


void UAbilityCost_ItemStack::ApplyCost(const UNeuroBaseGameplayAbility* Ability,
                                       const FGameplayAbilitySpecHandle Handle, 
                                       const FGameplayAbilityActorInfo* AbilityInfo) const
{
	const UGameplayAbility_FromEquipment* EquipmentAbility = Cast<const UGameplayAbility_FromEquipment>(Ability);  
	
	if (!EquipmentAbility)
		return;
	
	int32 AbilityLevel = Ability->GetAbilityLevel(Handle, AbilityInfo);
	const int32 NumStack = FMath::TruncToInt(Quantity.GetValueAtLevel(AbilityLevel));
	UNeuroInventoryItemInstance* ItemInstance = EquipmentAbility->GetAssociatedItem();
	if (!ItemInstance)
		return;
	
	ItemInstance->RemoveStatTag(Tag, NumStack);
}
