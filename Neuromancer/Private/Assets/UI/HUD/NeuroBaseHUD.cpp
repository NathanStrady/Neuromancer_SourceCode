// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/HUD/NeuroBaseHUD.h"

#include "Assets/UI/UINeuroExtension.h"
#include "Assets/UI/Widget/NeuroBaseLayout.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "Blueprint/UserWidget.h"


void ANeuroBaseHUD::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

void ANeuroBaseHUD::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetOwningPlayerController() ? GetOwningPlayerController()->GetLocalPlayer() : nullptr)
	{
		CreateLayoutWidget(LocalPlayer);
	}

}

void ANeuroBaseHUD::AddLayoutToViewport(const ULocalPlayer* LocalPlayer, UNeuroBaseLayout* NewLayout)
{
	NewLayout->SetPlayerContext(LocalPlayer);
	NewLayout->AddToPlayerScreen(1000);
	Layout = NewLayout;
	
}

void ANeuroBaseHUD::RemoveLayoutFromViewport(const ULocalPlayer* LocalPlayer, UNeuroBaseLayout* LayoutToRemove)
{
	TWeakPtr<SWidget> LayoutSlateWidget = LayoutToRemove->GetCachedWidget();
	if (LayoutSlateWidget.IsValid())
	{
		LayoutToRemove->RemoveFromParent();
		if (Layout == LayoutToRemove)
			Layout = nullptr;
	}
}

void ANeuroBaseHUD::CreateLayoutWidget(ULocalPlayer* LocalPlayer)
{
	if (APlayerController* PlayerController = LocalPlayer->GetPlayerController(GetWorld()))
	{
		TSubclassOf<UNeuroBaseLayout> LayoutWidgetClass = GetLayoutWidgetClass(LocalPlayer);
		if (ensure(LayoutWidgetClass && !LayoutWidgetClass->HasAnyClassFlags(CLASS_Abstract)))
		{
			UNeuroBaseLayout* NewLayout = CreateWidget<UNeuroBaseLayout>(PlayerController, LayoutWidgetClass);
			AddLayoutToViewport(LocalPlayer, NewLayout);
			
			if (BaseWidgetToActivatePerLayer.Num() > 0)
			{
				for (const TPair<FGameplayTag, FNeuroWidgetClassArray>& Pair : BaseWidgetToActivatePerLayer)
				{
					const FGameplayTag& LayerTag = Pair.Key;
					const FNeuroWidgetClassArray& WidgetArray = Pair.Value;
			
					for (const auto& WidgetClass : WidgetArray.WidgetClasses)
					{
						UUINeuroExtension::PushContentToLayer_ForPlayer(PlayerController, LayerTag, WidgetClass);
					}
				}
			}
		}
	}
}

TSubclassOf<UNeuroBaseLayout> ANeuroBaseHUD::GetLayoutWidgetClass(ULocalPlayer* LocalPlayer) const
{
	return LayoutClass.LoadSynchronous();
}
