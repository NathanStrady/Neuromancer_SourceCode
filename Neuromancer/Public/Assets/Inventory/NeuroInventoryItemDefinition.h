// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"
#include "UObject/Object.h"
#include "NeuroInventoryItemDefinition.generated.h"

class UNeuroInventoryItemFragment;
/**
 * 
 */
UCLASS(Blueprintable, Const, Abstract)
class NEUROMANCER_API UNeuroInventoryItemDefinition : public UObject
{
	GENERATED_BODY()
	
public: 
	UNeuroInventoryItemDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display)
	FText DisplayName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display)
	TArray<TObjectPtr<UNeuroInventoryItemFragment>> Fragments;
	
	const UNeuroInventoryItemFragment* FindFragmentByClass(TSubclassOf<UNeuroInventoryItemFragment> FragmentClass) const;
};
