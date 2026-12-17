// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "NeuroStatusEffect.generated.h"

class UNeuroGameplayEffect;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroStatusEffect : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag StatusTag;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 MaxStackCount;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EGameplayEffectDurationType DurationType;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(EditCondition="DurationType==EGameplayEffectDurationType::HasDuration", EditConditionHides))
	float StatusDuration;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UNeuroGameplayEffect> GameplayEffectClass;
	
};
