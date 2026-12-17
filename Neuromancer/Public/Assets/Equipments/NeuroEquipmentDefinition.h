// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Attributes/NeuroBaseAttributeSet.h"
#include "Templates/SubclassOf.h"
#include "UObject/Object.h"
#include "NeuroEquipmentDefinition.generated.h"

class AActor;
class UNeuroEquipmentInstance;
class UNeuroAbilitySet;

USTRUCT(BlueprintType)
struct FNeuroEquipmentActorToSpawn {
	GENERATED_USTRUCT_BODY();
	
public:
	FNeuroEquipmentActorToSpawn(){}
	
	UPROPERTY(EditAnywhere, Category=Equipment)
	TSubclassOf<AActor> ActorToSpawn;

	UPROPERTY(EditAnywhere, Category=Equipment)
	FName AttachSocket;

	UPROPERTY(EditAnywhere, Category=Equipment)
	FTransform AttachTransform;
};


UCLASS(Blueprintable, Const, Abstract, BlueprintType)
class NEUROMANCER_API UNeuroEquipmentDefinition : public UObject
{
	GENERATED_BODY()
	
	UNeuroEquipmentDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
public:
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TSubclassOf<UNeuroEquipmentInstance> InstanceType;
	
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TArray<TObjectPtr<const UNeuroAbilitySet>> AbilitiesToGrant;
	
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TArray<FNeuroEquipmentActorToSpawn> ActorsToSpawn;
	
};
