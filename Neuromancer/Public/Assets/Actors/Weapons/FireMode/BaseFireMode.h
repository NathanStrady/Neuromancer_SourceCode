// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FireMode.h"
#include "UObject/Object.h"
#include "BaseFireMode.generated.h"
/**
 * 
 */
 UCLASS(Abstract, NotBlueprintable)
class NEUROMANCER_API UBaseFireMode : public UObject, public IFireMode
{
 	GENERATED_BODY()
 	
public:
 	virtual bool Fire_Implementation(ABaseWeapon* Weapon) override;
};
