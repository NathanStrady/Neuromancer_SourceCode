// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "Engine/SkeletalMesh.h"
#include "WeaponPrimaryDataAsset.generated.h"

/// Primary data asset describing a weapon.
/// Used to define core visual for a weapon,
/// and to support soft loading through the Asset Manager.
UCLASS(meta = (ToolTip = "Primary data asset describing a weapon."))
class NEUROMANCER_API UWeaponPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
#pragma region Constructors/Destructors
	UWeaponPrimaryDataAsset();
#pragma endregion
	
#pragma region PDA
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Type")
	FPrimaryAssetType AssetType;
	
	/// Returns the primary asset identifier used by the Asset Manager.
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
#pragma endregion
	
#pragma region Mesh
	/// Skeletal mesh used to represent the weapon in-world and in hands.
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Mesh", meta=(
		ToolTip="Skeletal mesh used to represent the weapon.", AssetBundles="Game"))
	TObjectPtr<USkeletalMesh> SkeletalMesh;

	/// Name of the socket used as the muzzle location for firing.
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Mesh", 
		meta=(ToolTip="Socket used as the muzzle location for firing.", AssetBundles="Game"))
	FName MuzzleSocketName;
#pragma endregion
};
