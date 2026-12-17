// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "NeuroAbilityListEntry.h"
#include "Assets/UI/Widget/NeuroBaseButton.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "NeuroAbilityButton.generated.h"


struct FNeuroHackingAbilityEntry;
class UNeuroBaseAbilitySystemComponent;
class UAbilitySystemComponent;

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroAbilityButton : public UNeuroBaseButton
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Ability Button")
	void SetAbilitySpec(const FAbilityEntry& Entry);
	
	virtual void OnButtonClicked() override;
	

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Ability Button")
	FGameplayAbilitySpecHandle AbilitySpecHandle;
	
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
};
