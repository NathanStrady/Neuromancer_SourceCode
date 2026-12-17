// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Equipments/NeuroEquipmentDefinition.h"

#include "Assets/Equipments/NeuroEquipmentInstance.h"

UNeuroEquipmentDefinition::UNeuroEquipmentDefinition(const FObjectInitializer& ObjectInitializer)
{
	InstanceType = UNeuroEquipmentInstance::StaticClass();
}
