// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Equipments/NeuroEquipmentManagerComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Assets/AbilitySystem/NeuroBaseAbilitySystemComponent.h"
#include "Assets/AbilitySystem/NeuroAbilitySet.h"
#include "Assets/Equipments/NeuroEquipmentDefinition.h"


UNeuroEquipmentInstance* FEquipmentList::AddEntry(TSubclassOf<UNeuroEquipmentDefinition> EquipmentDefinition)
{
	check(EquipmentDefinition);
	check(OwnerComponent);
	
	AActor* OwningActor = OwnerComponent->GetOwner();
	if (!OwningActor)
		return nullptr;
	
	const UNeuroEquipmentDefinition* EquipmentCDO = GetDefault<UNeuroEquipmentDefinition>(EquipmentDefinition);
	TSubclassOf<UNeuroEquipmentInstance> InstanceType = EquipmentCDO->InstanceType;
	
	if (!InstanceType)
	{
		InstanceType = UNeuroEquipmentInstance::StaticClass();
	}
	
	FAppliedEquipmentEntry& Entry = Entries.AddDefaulted_GetRef();
	Entry.EquipmentDefinition = EquipmentDefinition;
	Entry.EquipmentInstance = NewObject<UNeuroEquipmentInstance>(OwningActor, InstanceType);
	
	UNeuroEquipmentInstance* EquipmentInstance = Entry.EquipmentInstance;
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		for (const TObjectPtr<const UNeuroAbilitySet> &AbilitySet : EquipmentCDO->AbilitiesToGrant)
		{
			AbilitySet->GiveToAbilitySystem(ASC, &Entry.GrantedHandles, EquipmentInstance);
		}
	}
	EquipmentInstance->SpawnEquipmentActors(EquipmentCDO->ActorsToSpawn);
	return EquipmentInstance; 
}

void FEquipmentList::RemoveEntry(UNeuroEquipmentInstance* InEquipmentInstance)
{
	for (auto It = Entries.CreateIterator(); It; ++It)
	{
		FAppliedEquipmentEntry& Entry = *It;
		if (Entry.EquipmentInstance == InEquipmentInstance)
		{
			if (UNeuroBaseAbilitySystemComponent* NeuroASC = GetAbilitySystemComponent())
			{
				Entry.GrantedHandles.TakeFromAbilitySystem(NeuroASC);
			}
			
			Entry.EquipmentInstance->DestroyEquipmentActors();
			It.RemoveCurrent();
		}
	}
}

UNeuroBaseAbilitySystemComponent* FEquipmentList::GetAbilitySystemComponent() const
{
	check(OwnerComponent);
	AActor* OwningActor = OwnerComponent->GetOwner();
	return Cast<UNeuroBaseAbilitySystemComponent>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwningActor));
}

UNeuroEquipmentManagerComponent::UNeuroEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, EquipmentList(this)
{
}

UNeuroEquipmentInstance* UNeuroEquipmentManagerComponent::EquipItem(
	TSubclassOf<UNeuroEquipmentDefinition> EquipmentDefinition)
{
	if (!EquipmentDefinition)
		return nullptr; 
	
	UNeuroEquipmentInstance* Result = EquipmentList.AddEntry(EquipmentDefinition);
	if (Result)
	{
		Result->OnEquipped();
	}
	
	return Result; 
}

void UNeuroEquipmentManagerComponent::UnEquipItem(UNeuroEquipmentInstance* InEquipmentInstance)
{
	if (!InEquipmentInstance) return;
	EquipmentList.RemoveEntry(InEquipmentInstance);
	InEquipmentInstance->OnUnequipped();
}

void UNeuroEquipmentManagerComponent::UninitializeComponent()
{
	for (FAppliedEquipmentEntry& Entry : EquipmentList.Entries)
	{
		if (Entry.EquipmentInstance)
		{
			UnEquipItem(Entry.EquipmentInstance);
		}
	}
	Super::UninitializeComponent();
}


