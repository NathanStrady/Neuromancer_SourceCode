// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "NeuroBaseAbilitySystemComponent.generated.h"

class UNeuroAbilitySet;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroBaseAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNeuroAbilitySet> ReactiveAbilities;
	
	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
	void ProcessAbilityInput(const float DeltaTime, const bool bGamePaused);
	

	
protected:
	TArray<FGameplayAbilitySpecHandle> InputPressedSpecHandle;
	TArray<FGameplayAbilitySpecHandle> InputHeldSpecHandle;
	TArray<FGameplayAbilitySpecHandle> InputReleasedSpecHandle;
	

};
