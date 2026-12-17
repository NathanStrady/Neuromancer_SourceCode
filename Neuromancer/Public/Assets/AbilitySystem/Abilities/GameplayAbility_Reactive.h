// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "GameplayAbility_Reactive.generated.h"

class UNeuroStatusEffect;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UGameplayAbility_Reactive : public UNeuroBaseGameplayAbility
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UNeuroStatusEffect> StatusEffectDA;
	
};
