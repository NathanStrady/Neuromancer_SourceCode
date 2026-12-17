// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseFireMode.h"
#include "FireMode.h"
#include "UObject/Object.h"
#include "SemiAuto.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class NEUROMANCER_API USemiAuto : public UBaseFireMode
{
	GENERATED_BODY()

protected:
	UPROPERTY(Transient, BlueprintReadWrite)
	bool bTriggerReleased = true;
};
