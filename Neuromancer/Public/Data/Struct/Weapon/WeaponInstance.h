// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/DataAsset/WeaponPrimaryDataAsset.h"
#include "UObject/ObjectMacros.h"
#include "UObject/PrimaryAssetId.h"
#include "WeaponInstance.generated.h"


USTRUCT(BlueprintType)
struct FWeaponInstance
{
	GENERATED_USTRUCT_BODY();
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Id", 
		meta=(ToolTip="Weapon Data Asset"))
	TSoftObjectPtr<UWeaponPrimaryDataAsset> WeaponData;
	
	UPROPERTY(Transient, EditAnywhere, BlueprintReadWrite, Category="Ammo")
	int CurrentAmmo = 0;

	UPROPERTY(Transient, EditAnywhere, BlueprintReadWrite, Category="Ammo")
	int CurrentClipAmmo = 0;
	
	UPROPERTY(Transient, EditAnywhere, BlueprintReadWrite, Category="Fire Mode")
	uint8 CurrentFireModeIndex = 0;
};
