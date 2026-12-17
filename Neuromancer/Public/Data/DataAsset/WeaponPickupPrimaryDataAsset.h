// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "WeaponPickupPrimaryDataAsset.generated.h"

/**
 * 
 */
UCLASS(meta = (ToolTip = "Primary data asset describing a weapon pickup."))
class NEUROMANCER_API UWeaponPickupPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
	
	
public:
#pragma region Constructors/Destructors
	UWeaponPickupPrimaryDataAsset();
#pragma endregion 
	
#pragma region PDA
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Type")
	FPrimaryAssetType AssetType;
	
	/// Returns the primary asset identifier used by the Asset Manager.
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
#pragma endregion

#pragma region Mesh
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Mesh", 
		meta=(ToolTip="Mesh for the pickup weapon", AssetBundles="Game"))
	TObjectPtr<USkeletalMesh> PickupMesh;
#pragma endregion
	
};
