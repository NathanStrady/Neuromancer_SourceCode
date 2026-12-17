// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/Equipments/NeuroEquipmentInstance.h"
#include "NeuroWeaponInstance.generated.h"

struct FNeuroEquipmentActorToSpawn;

USTRUCT(BlueprintType)
struct FBaseAnimLayerSelectionSet
{
	GENERATED_USTRUCT_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> DefaultLayer;
	
	TSubclassOf<UAnimInstance> SelectAnimLayer() const;
};

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroWeaponInstance : public UNeuroEquipmentInstance
{
	GENERATED_BODY()
	
	
public:
	virtual void OnEquipped() override;
	virtual void OnUnequipped() override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Animation)
	FBaseAnimLayerSelectionSet EquippedAnimSet;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Animation)
	FBaseAnimLayerSelectionSet UnequippedAnimSet;
	
};
