// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroInventoryItemInstance.h"
#include "Assets/Equipments/NeuroEquipmentInstance.h"
#include "Components/ActorComponent.h"
#include "NeuroQuickbarComponent.generated.h"


class UNeuroAbilitySet;
class UNeuroEquipmentManagerComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEUROMANCER_API UNeuroQuickbarComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:
	UNeuroQuickbarComponent();
	
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TArray<TObjectPtr<const UNeuroAbilitySet>> AbilitiesToGrant;
	
	UFUNCTION(BlueprintPure)
	UNeuroEquipmentInstance* GetEquippedItem() const { return EquippedItem; }
	
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	void EquipItemNextSlot();
	void EquipItemPrevSlot();
protected:
	UPROPERTY(EditDefaultsOnly)
	int32 NumSlots = 9;
	
	UPROPERTY()
	TObjectPtr<UNeuroEquipmentInstance> EquippedItem = nullptr;
	
	UFUNCTION(BlueprintCallable, Category=Quickbar)
	void SetActiveSlotIndex(int32 InActiveSlotIndex);
	
	UFUNCTION(BlueprintCallable, Category=Quickbar)
	void AddItemToSlot(int32 InSlotIndex, UNeuroInventoryItemInstance* ItemInstance);
	
	UFUNCTION(BlueprintCallable, Category=Quickbar)
	UNeuroInventoryItemInstance* RemoveItemFromSlot(int32 InSlotIndex);
	
	void EquipItemInSlot();
	void UnEquipItemInSlot();
	
private:
	UPROPERTY()
	int32 ActiveSlotIndex = -1;
	
	UPROPERTY(VisibleInstanceOnly, meta=(AllowPrivateAccess=true))
	TArray<TObjectPtr<UNeuroInventoryItemInstance>> Slots;
	
	UNeuroEquipmentManagerComponent* FindEquipmentManager() const;
		
};
