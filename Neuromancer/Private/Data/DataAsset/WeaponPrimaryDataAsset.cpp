// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/DataAsset/WeaponPrimaryDataAsset.h"

UWeaponPrimaryDataAsset::UWeaponPrimaryDataAsset()
{
	AssetType = "WeaponData";
}

FPrimaryAssetId UWeaponPrimaryDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(AssetType, GetFName());
}
