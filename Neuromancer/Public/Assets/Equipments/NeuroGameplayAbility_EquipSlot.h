// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "NeuroGameplayAbility_EquipSlot.generated.h"

// TODO (polish) : gameplay ability that doesn't follow the flow of the other ability since it was created for supporting scrolling values
UCLASS()
class NEUROMANCER_API UNeuroGameplayAbility_EquipSlot : public UNeuroBaseGameplayAbility
{
	GENERATED_BODY()
	
public:
	UNeuroGameplayAbility_EquipSlot();
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;	
	
};
