// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroInventoryItemDefinition.h"
#include "NeuroInventoryItemInstance.h"
#include "UObject/Object.h"
#include "NeuroInventoryItemFragment.generated.h"

/**
 * 
 */
UCLASS(MinimalAPI, DefaultToInstanced, EditInlineNew, Abstract)
class UNeuroInventoryItemFragment : public UObject
{
	GENERATED_BODY()
	
public:
	virtual void OnInstanceCreated(UNeuroInventoryItemInstance* Instance);
};
