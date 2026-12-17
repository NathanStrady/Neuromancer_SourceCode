// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/Equipments/NeuroEquipmentDefinition.h"
#include "Assets/Inventory/NeuroInventoryItemFragment.h"
#include "NeuroInventoryFragment_EquippableItem.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroInventoryFragment_EquippableItem : public UNeuroInventoryItemFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UNeuroEquipmentDefinition> EquipmentDefinition;
};
