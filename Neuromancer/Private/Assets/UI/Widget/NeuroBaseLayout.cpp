// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/NeuroBaseLayout.h"
#include "GameplayTagContainer.h"
#include "Assets/UI/Widget/NeuroActivatableWidgetContainer.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SOverlay.h"

void UNeuroBaseLayout::FindAndRemoveWidgetFromLayer(UNeuroBaseActivableWidget* WidgetToRemove)
{
	for (const auto& LayerKVP  : Layers)
	{
		LayerKVP.Value->RemoveWidget(*WidgetToRemove);
	}
}

UNeuroActivatableWidgetContainer* UNeuroBaseLayout::GetLayerWidget(FGameplayTag LayerName) const
{
	return Layers.FindRef(LayerName);
}

void UNeuroBaseLayout::RegisterLayer(FGameplayTag LayerTag, UNeuroActivatableWidgetContainer* LayerWidget)
{
	if (!IsDesignTime())
	{
		Layers.Add(LayerTag, LayerWidget);
	}
}


