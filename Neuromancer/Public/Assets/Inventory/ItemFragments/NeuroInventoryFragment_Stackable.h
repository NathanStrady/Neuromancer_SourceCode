// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/Inventory/NeuroInventoryItemFragment.h"
#include "NeuroInventoryFragment_Stackable.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroInventoryFragment_Stackable : public UNeuroInventoryItemFragment
{
	GENERATED_BODY()
	
public:
	UNeuroInventoryFragment_Stackable();
	
	UPROPERTY(EditAnywhere, Category="Stackable")
	int32 MaxStackCount; 
	
	virtual void OnInstanceCreated(UNeuroInventoryItemInstance* Instance) override;
	
};
