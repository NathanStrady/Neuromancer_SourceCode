// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseAbilityCost.h"
#include "Abilities/GameplayAbility.h"
#include "NeuroBaseGameplayAbility.generated.h"

class ANeuroCharacter;
class ANeuroPlayerController;

UENUM(BlueprintType)
enum class EBaseAbilityActivationPolicy : uint8
{
	OnInputTriggered,
	WhileInputActive,
	AutoActivate,
	OnGameplayEvent
};

UCLASS(Abstract, HideCategories = Input)
class NEUROMANCER_API UNeuroBaseGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UNeuroBaseGameplayAbility(const FObjectInitializer& InitializerModule = FObjectInitializer::Get());
	
	UFUNCTION(BlueprintPure)
	FName GetAbilityName() const { return AbilityName; }
	
	UFUNCTION(BlueprintPure)
	TArray<UBaseAbilityCost*> GetAdditionalCosts() const { return AdditionalCosts; }
	
	UFUNCTION(BlueprintPure)
	ANeuroPlayerController* GetPlayerControllerFromActorInfo() const;

	UFUNCTION(BlueprintPure)
	ANeuroCharacter* GetControllerFromActorInfo() const;

	UFUNCTION(BlueprintPure)
	EBaseAbilityActivationPolicy GetActivationPolicy() const{ return ActivationPolicy; }

	UFUNCTION(BlueprintPure)
	bool IsCancellableOnSecondPress() const { return bCancelOnSecondPress; }
	
protected:
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	virtual bool CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
	virtual void ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability Display")
	FName AbilityName = NAME_None;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Costs)
	TArray<TObjectPtr<UBaseAbilityCost>> AdditionalCosts; 
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability Activation")
	EBaseAbilityActivationPolicy ActivationPolicy;
	
	UPROPERTY(EditDefaultsOnly, Category="Ability Cancel", meta=(ToolTip="Only effect on OnInputTriggered policy since it is used for cancelling an ability on second press."))
	bool bCancelOnSecondPress = false;
};
