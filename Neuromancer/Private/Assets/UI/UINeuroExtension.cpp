// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/UINeuroExtension.h"

#include "GameplayTagContainer.h"
#include "Assets/UI/HUD/NeuroBaseHUD.h"
#include "Assets/UI/Widget/NeuroBaseActivableWidget.h"
#include "Assets/UI/Widget/NeuroBaseLayout.h"
#include "GameFramework/PlayerController.h"
#include "Templates/SubclassOf.h"

UNeuroBaseActivableWidget* UUINeuroExtension::PushContentToLayer_ForPlayer(APlayerController* PlayerController,
                                                                           FGameplayTag LayerName, TSubclassOf<UNeuroBaseActivableWidget> WidgetClass)
{
	if (!PlayerController || !WidgetClass)
		return nullptr;
	
	ANeuroBaseHUD* HUD = PlayerController->GetHUD<ANeuroBaseHUD>();
	if (!HUD)
		return nullptr;
	
	UNeuroBaseLayout* Layout = HUD->GetLayout();
	if (!Layout)
		return nullptr;
	
	return Layout->PushWidgetToLayerStack<UNeuroBaseActivableWidget>(LayerName, WidgetClass);
}

void UUINeuroExtension::PopContentFromLayer_ForPlayer(APlayerController* PlayerController,
	UNeuroBaseActivableWidget* WidgetToRemove)
{
	if (!PlayerController)
		return;
	
	ANeuroBaseHUD* HUD = PlayerController->GetHUD<ANeuroBaseHUD>();
	if (!HUD)
		return;
	
	if (UNeuroBaseLayout* Layout = HUD->GetLayout())
	{
		Layout->FindAndRemoveWidgetFromLayer(WidgetToRemove);
	}
}
