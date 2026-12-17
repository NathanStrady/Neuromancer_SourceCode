// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroEquipmentInstance.h"
#include "Assets/AbilitySystem/NeuroAbilitySet.h"
#include "Components/ActorComponent.h"
#include "NeuroEquipmentManagerComponent.generated.h"

class UAbilitySystemComponent;
class UNeuroEquipmentDefinition;
class UNeuroBaseAbilitySystemComponent;

USTRUCT(BlueprintType)
struct FAppliedEquipmentEntry
{
	GENERATED_USTRUCT_BODY();
private:
	friend class UNeuroEquipmentManagerComponent;
	friend struct FEquipmentList;
	
	UPROPERTY()
	TSubclassOf<UNeuroEquipmentDefinition> EquipmentDefinition;
	
	UPROPERTY()
	UNeuroEquipmentInstance* EquipmentInstance = nullptr;
	
	UPROPERTY()
	FNeuroAbilitySet_GrantedHandles GrantedHandles;
};

USTRUCT(BlueprintType)
struct FEquipmentList
{
	GENERATED_USTRUCT_BODY();
	
public:
	FEquipmentList(): OwnerComponent(nullptr) {};
	
	FEquipmentList(UActorComponent* Owner)
	{
		OwnerComponent = Owner;
	}
	
	UNeuroEquipmentInstance* AddEntry(TSubclassOf<UNeuroEquipmentDefinition> EquipmentDefinition);
	void RemoveEntry(UNeuroEquipmentInstance* InEquipmentInstance);
	
	UNeuroBaseAbilitySystemComponent* GetAbilitySystemComponent() const;

private:
	friend class UNeuroEquipmentManagerComponent;
	
	UPROPERTY()
	TArray<FAppliedEquipmentEntry> Entries;
	
	UPROPERTY()
	TObjectPtr<UActorComponent> OwnerComponent;
};


UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEUROMANCER_API UNeuroEquipmentManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UNeuroEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	UFUNCTION(BlueprintCallable, Category=Equipment)
	UNeuroEquipmentInstance* EquipItem(TSubclassOf<UNeuroEquipmentDefinition> EquipmentDefinition);
	
	UFUNCTION(BlueprintCallable, Category=Equipment)
	void UnEquipItem(UNeuroEquipmentInstance* InEquipmentInstance);
	
	void UninitializeComponent() override;
	

	
private:
	UPROPERTY()
	FEquipmentList EquipmentList;
		
};
