// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "UObject/Object.h"
#include "NeuroAbilityListEntry.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnAbilityEntryActivated);


USTRUCT(BlueprintType)
struct FAbilityEntry
{
	GENERATED_USTRUCT_BODY()
	
	UPROPERTY(BlueprintReadWrite)
	FName AbilityName; 
	
	UPROPERTY(BlueprintReadOnly)
	FGameplayAbilitySpecHandle AbilityHandle;
};



UCLASS()
class NEUROMANCER_API UNeuroAbilityListEntry : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	FAbilityEntry AbilityEntry;

};
