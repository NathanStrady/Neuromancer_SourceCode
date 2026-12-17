// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroBaseAbilitySystemComponent.h"
#include "Abilities/NeuroBaseGameplayAbility.h"
#include "Engine/DataAsset.h"
#include "NeuroAbilitySet.generated.h"


USTRUCT(BlueprintType)
struct FNeuroBaseAbilitySet_GameplayAbility
{
	GENERATED_USTRUCT_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UNeuroBaseGameplayAbility> Ability = nullptr;
	
	UPROPERTY(EditDefaultsOnly)
	int32 AbilityLevel = 1;
	
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag InputTag;
};

USTRUCT(BlueprintType)
struct FNeuroAbilitySet_GrantedHandles
{
	GENERATED_USTRUCT_BODY()
	
public:
	void AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle);
	void AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle);
	void AddAttributeSet(UAttributeSet* Set);
	void TakeFromAbilitySystem(UNeuroBaseAbilitySystemComponent* NeuroASC);
	
protected:
	UPROPERTY(VisibleInstanceOnly, Category=Debug);
	TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;
	
	UPROPERTY(VisibleInstanceOnly, Category=Debug);
	TArray<FActiveGameplayEffectHandle> GameplayEffectHandles;
	
	UPROPERTY(VisibleInstanceOnly, Category=Debug);
	TArray<TObjectPtr<UAttributeSet>>  GrantedAttributeSets;
};

/**
 * 
 */
UCLASS(BlueprintType)
class NEUROMANCER_API UNeuroAbilitySet : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UNeuroAbilitySet(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	void GiveToAbilitySystem(UAbilitySystemComponent* ASC,  FNeuroAbilitySet_GrantedHandles* OutGrantedHandles, UObject* SourceObject = nullptr) const;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "GameplayAbilities")
	TArray<FNeuroBaseAbilitySet_GameplayAbility> GrantedGameplayAbilities;
};
