// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NeuroBaseWidget.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroBaseWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void OnShowWidget();
	void OnHideWidget();
	void OnDestroyWidget();
	void OnCreateWidget();
	
	
protected:
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="On Hide Widget"))
	void K2_OnHideWidget();

	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="On Show Widget"))
	void K2_OnShowWidget();
	
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="On Destroy Widget"))
	void K2_OnDestroyWidget();

	// Do not use any latent actions when implementing this in Blueprint, as it will be culled on next tick
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="On Create Widget"))
	void K2_OnCreateWidget();
	
};
