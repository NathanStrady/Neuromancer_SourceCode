// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NeuroActivatableWidgetContainer.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "NeuroBaseLayout.generated.h"

class SBox;
class SOverlay;
class UNeuroActivatableWidgetContainer;
class UNeuroBaseActivableWidget;
struct FGameplayTag;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroBaseLayout : public UNeuroBaseWidget
{
	GENERATED_BODY()
	
public:
	template <typename ActivatableWidgetT = UNeuroBaseActivableWidget>
	ActivatableWidgetT* PushWidgetToLayerStack(FGameplayTag LayerName, UClass* ActivatableWidgetClass)
	{
		if (UNeuroActivatableWidgetContainer* Layer = GetLayerWidget(LayerName))
		{
			return Layer->AddWidget<ActivatableWidgetT>(ActivatableWidgetClass);
		}
		return nullptr;
	}
	
	template <typename ActivatableWidgetT = UNeuroBaseWidget>
	ActivatableWidgetT* FindWidgetOfClass(FGameplayTag LayerName) const
	{
		if (UNeuroActivatableWidgetContainer* Layer = GetLayerWidget(LayerName))
		{
			return Cast<ActivatableWidgetT>(Layer->GetActiveWidget());
		}
		return nullptr;
	}


	void FindAndRemoveWidgetFromLayer(UNeuroBaseActivableWidget* WidgetToRemove);
	
	UNeuroActivatableWidgetContainer* GetLayerWidget(FGameplayTag LayerName) const;
	
protected:
	UFUNCTION(BlueprintCallable)
	void RegisterLayer(FGameplayTag LayerTag, UNeuroActivatableWidgetContainer* LayerWidget);

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	TObjectPtr<UNeuroActivatableWidgetContainer> GameLayer;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	TObjectPtr<UNeuroActivatableWidgetContainer> MenuLayer;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	TObjectPtr<UNeuroActivatableWidgetContainer> ModalLayer;
	
private:
	UPROPERTY(Transient)
	TMap<FGameplayTag, TObjectPtr<UNeuroActivatableWidgetContainer>> Layers;
	
};
