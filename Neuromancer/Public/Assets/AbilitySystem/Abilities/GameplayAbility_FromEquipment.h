// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "Assets/Equipments/NeuroEquipmentInstance.h"
#include "Assets/Weapons/BaseWeapon.h"
#include "GameplayAbility_FromEquipment.generated.h"

class ABaseWeapon;
class UNeuroInventoryItemInstance;
class UNeuroEquipmentInstance;

UCLASS()
class NEUROMANCER_API UGameplayAbility_FromEquipment : public UNeuroBaseGameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	UNeuroInventoryItemInstance* GetAssociatedItem() const;
	
	UFUNCTION(BlueprintCallable)
	UNeuroEquipmentInstance* GetAssociatedEquipment() const;
};
