// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "WeaponEnum.generated.h"


UENUM(BlueprintType)
enum class EWeaponEnum : uint8
{
	WT_RIFLE = 0 UMETA(DisplayName = "Rifle"),
	WT_PISTOL = 1 UMETA(DisplayName = "Pistol"),
	WT_SNIPER = 2 UMETA(DisplayName = "Sniper"),
	WT_SHOTGUN = 3 UMETA(DisplayName = "Shotgun")
};