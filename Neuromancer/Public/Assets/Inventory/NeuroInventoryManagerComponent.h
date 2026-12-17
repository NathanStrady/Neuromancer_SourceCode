// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/Equipments/NeuroEquipmentInstance.h"
#include "Components/ActorComponent.h"
#include "NeuroInventoryManagerComponent.generated.h"


class UNeuroInventoryItemDefinition;
class UNeuroInventoryItemInstance;

USTRUCT(Blueprintable, BlueprintType)
struct FNeuroInventoryEntry
{
	GENERATED_USTRUCT_BODY()
	
private:
	friend class UNeuroInventoryManagerComponent;
	
	UPROPERTY(VisibleInstanceOnly, Instanced, Category="Debug", meta=(AllowPrivateAccess=true))
	TObjectPtr<UNeuroInventoryItemInstance> ItemInstance = nullptr;
	
	int32 StackCount = 0;
};

USTRUCT()
struct FStackingResult
{
	GENERATED_USTRUCT_BODY()
	
public: 
	FStackingResult() = default;
	
	FStackingResult(FNeuroInventoryEntry* InEntry, int32 InAvailableSpace) : 
	Entry(InEntry), 
	AvailableSpace(InAvailableSpace) 
	{};
	
	FNeuroInventoryEntry* Entry = nullptr; 
	int32 AvailableSpace = 0;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEUROMANCER_API UNeuroInventoryManagerComponent : public UActorComponent
{
	GENERATED_BODY()

private:
	UPROPERTY(VisibleInstanceOnly, meta=(AllowPrivateAccess=true))
	TArray<FNeuroInventoryEntry> CaseItems;
	
	bool CanAddItem() const;
	void AddItemToSlot(TSubclassOf<UNeuroInventoryItemDefinition> ItemDefinition);
	
	
	int32 StackIntoExistingItem(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount);
	FStackingResult FindExistingItemWithAvailableSpace(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount);
	FNeuroInventoryEntry* CreateAndAddEntry(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount);
public:	
	UNeuroInventoryManagerComponent();
	
	UFUNCTION(BlueprintCallable, Category="Inventory Manager")
	UNeuroInventoryItemInstance* AddItemInstanceByDef(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount);
protected:
	FNeuroInventoryEntry* AddItemByDef(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount);

public:	
	virtual void OnItemPicked(TSubclassOf<UNeuroInventoryItemDefinition> ItemDef, int32 StackCount);
};
