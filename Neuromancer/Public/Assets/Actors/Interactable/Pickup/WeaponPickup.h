// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/Actors/Interactable/Interactable.h"
#include "Data/DataDriven.h"
#include "Data/DataAsset/WeaponPickupPrimaryDataAsset.h"
#include "Data/Struct/Weapon/WeaponInstance.h"
#include "GameFramework/Actor.h"
#include "WeaponPickup.generated.h"

UCLASS()
class NEUROMANCER_API AWeaponPickup : public AActor, 
public IInteractable, public IDataDriven
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponPickup();
	
#pragma region Data
	/// Skeletal mesh used to represent the weapon in the world.
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Data")
	TSoftObjectPtr<UWeaponPickupPrimaryDataAsset> WeaponPickupId;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Data")
	FWeaponInstance WeaponInstance;
#pragma endregion
	
#pragma region Components 
	/// Visual representation of the weapon pickup.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", 
		meta=(ToolTip="Skeletal mesh used to visually represent the weapon pickup in the world."))
	TObjectPtr<USkeletalMeshComponent> Mesh;
#pragma endregion
	
#pragma region Interaction
	
#pragma endregion
	
	

};
