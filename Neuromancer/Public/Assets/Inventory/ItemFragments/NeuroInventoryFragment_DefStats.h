// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/Inventory/NeuroInventoryItemFragment.h"
#include "Engine/DataTable.h"
#include "NeuroInventoryFragment_DefStats.generated.h"

struct FWeaponData;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroInventoryFragment_DefStats : public UNeuroInventoryItemFragment
{
	GENERATED_BODY()
	
public:
	UNeuroInventoryFragment_DefStats(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	UPROPERTY(EditDefaultsOnly)
	FDataTableRowHandle StatsRow; 
	
	const FWeaponData* GetStats() const;
	
	virtual void OnInstanceCreated(UNeuroInventoryItemInstance* Instance) override;
	
};
