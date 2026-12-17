// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NeuroInventoryItemDefinition.h"
#include "Templates/SubclassOf.h"
#include "UObject/Object.h"
#include "NeuroInventoryItemInstance.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroInventoryItemInstance : public UObject
{
	GENERATED_BODY()
	
private:
	UPROPERTY(VisibleAnywhere, Category="Debug", meta=(AllowPrivateAccess=true))
	TSubclassOf<UNeuroInventoryItemDefinition> ItemDef;
	
	UPROPERTY(VisibleAnywhere, Category="Debug", meta=(AllowPrivateAccess=true))
	TMap<FGameplayTag, float> StatTags;
	
public:
	void InitializeFromDefinition();
	
	void InitInstance(TSubclassOf<UNeuroInventoryItemDefinition> InitItemDef);
	
	UNeuroInventoryItemDefinition* GetItemDef() const;
	TSubclassOf<UNeuroInventoryItemDefinition> GetItemDefClass() const;
	
	static UNeuroInventoryItemInstance* CreateItemInstance(UObject* Outer, TSubclassOf<UNeuroInventoryItemDefinition> InItemDef);
	
	void AddStatTag(const FGameplayTag& Tag, float StackCount);
	void RemoveStatTag(const FGameplayTag& Tag, float StackCount);
	float GetStatTagStack(const FGameplayTag& Tag) const;
	
	UFUNCTION(BlueprintCallable, Category="Item Instance", BlueprintPure, meta=(DeterminesOutputType=FragmentClass))
	const UNeuroInventoryItemFragment* FindFragmentByClass(TSubclassOf<UNeuroInventoryItemFragment> FragmentClass) const;
	
	template<typename ResultClass>
	ResultClass* FindFragmentByClass() const
	{
		return (ResultClass*)FindFragmentByClass(ResultClass::StaticClass());
	}
};
