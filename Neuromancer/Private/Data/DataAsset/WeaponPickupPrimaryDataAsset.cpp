// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/DataAsset/WeaponPickupPrimaryDataAsset.h"

UWeaponPickupPrimaryDataAsset::UWeaponPickupPrimaryDataAsset()
{
	AssetType = "WeaponPickupData";
}

FPrimaryAssetId UWeaponPickupPrimaryDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(AssetType, GetFName());
}
