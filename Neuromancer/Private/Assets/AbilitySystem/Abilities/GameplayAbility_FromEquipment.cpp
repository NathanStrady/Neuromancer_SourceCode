// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/AbilitySystem/Abilities/GameplayAbility_FromEquipment.h"
#include "Assets/Inventory/NeuroInventoryItemInstance.h"
#include "Assets/Equipments/NeuroEquipmentInstance.h"

UNeuroInventoryItemInstance* UGameplayAbility_FromEquipment::GetAssociatedItem() const
{
	if (const UNeuroEquipmentInstance* EqInstance = GetAssociatedEquipment())
	{
		return EqInstance->GetInstigator<UNeuroInventoryItemInstance>();
	}
	return nullptr;
}

UNeuroEquipmentInstance* UGameplayAbility_FromEquipment::GetAssociatedEquipment() const
{
	const FGameplayAbilitySpec* Spec = GetCurrentAbilitySpec();
	if (!Spec)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] GetCurrentAbilitySpec() returned null."), *GetName());
		return nullptr;
	}

	UObject* SourceObject = Spec->SourceObject.Get();

	UE_LOG(LogTemp, Log, TEXT("[%s] SourceObject = %s"), 
		*GetName(), 
		SourceObject ? *SourceObject->GetName() : TEXT("nullptr"));

	return Cast<UNeuroEquipmentInstance>(SourceObject);
}
