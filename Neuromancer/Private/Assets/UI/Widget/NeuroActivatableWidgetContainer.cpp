// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/NeuroActivatableWidgetContainer.h"
#include "Assets/UI/Widget/NeuroBaseActivableWidget.h"
#include "Slate/SObjectWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SWidgetSwitcher.h"

UNeuroBaseActivableWidget* NeuroActivatableWidgetFromSlate(const TSharedPtr<SWidget>& SlateWidget)
{
	if (SlateWidget && SlateWidget != SNullWidget::NullWidget && SlateWidget->GetMetaData<FNeuroActivatableSlateMetadata>().IsValid())
	{
		if (TSharedPtr<SObjectWidget> ObjectWidget = StaticCastSharedPtr<SObjectWidget>(SlateWidget))
		{
			return Cast<UNeuroBaseActivableWidget>(ObjectWidget->GetWidgetObject());
		}
	}
	return nullptr;
}


UNeuroBaseActivableWidget* UNeuroActivatableWidgetContainer::GetActiveWidget() const
{
	return MySwitcher.IsValid() ? NeuroActivatableWidgetFromSlate(MySwitcher->GetActiveWidget()) : nullptr;
}

UNeuroBaseActivableWidget* UNeuroActivatableWidgetContainer::AddWidgetInternal(TSubclassOf<UNeuroBaseActivableWidget> ActivatableWidgetClass)
{
	APlayerController* PlayerController = GetOwningPlayer();
	if (!PlayerController)
		return nullptr;

	UNeuroBaseActivableWidget* WidgetInstance = CreateWidget<UNeuroBaseActivableWidget>(PlayerController, ActivatableWidgetClass);
	if (!WidgetInstance)
		return nullptr;

	RegisterInstanceInternal(*WidgetInstance);
	return WidgetInstance;
}

void UNeuroActivatableWidgetContainer::SetSwitcherIndex(int32 TargetIndex)
{
	if (!MySwitcher.IsValid() || MySwitcher->GetActiveWidgetIndex() == TargetIndex)
		return;

	if (DisplayedWidget)
	{
		DisplayedWidget->OnDeactivated().RemoveAll(this);
		if (DisplayedWidget->IsActive())
		{
			DisplayedWidget->DeactivateWidget();
		}
		else if (MySwitcher->GetActiveWidgetIndex() != 0)
		{
			bRemoveDisplayedWidgetPostSwitch = true;
		}
	}

	MySwitcher->SetActiveWidgetIndex(TargetIndex);
	HandleActiveIndexChanged(TargetIndex);
}

void UNeuroActivatableWidgetContainer::HandleActiveIndexChanged(int32 ActiveWidgetIndex)
{
	while (MySwitcher->GetNumWidgets() - 1 > ActiveWidgetIndex)
	{
		TSharedPtr<SWidget> WidgetToRelease = MySwitcher->GetWidget(MySwitcher->GetNumWidgets() - 1);
		if (ensure(WidgetToRelease))
		{
			ReleaseWidget(WidgetToRelease.ToSharedRef());
		}
	}

	if (DisplayedWidget && bRemoveDisplayedWidgetPostSwitch)
	{
		if (TSharedPtr<SWidget> DisplayedSlateWidget = DisplayedWidget->GetCachedWidget())
		{
			ReleaseWidget(DisplayedSlateWidget.ToSharedRef());
		}
	}
	bRemoveDisplayedWidgetPostSwitch = false;

	DisplayedWidget = NeuroActivatableWidgetFromSlate(MySwitcher->GetActiveWidget());
	if (DisplayedWidget)
	{
		SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		DisplayedWidget->OnDeactivated().AddUObject(this, &UNeuroActivatableWidgetContainer::HandleActiveWidgetDeactivated, ToRawPtr(DisplayedWidget));
		DisplayedWidget->ActivateWidget();
	}
	else
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UNeuroActivatableWidgetContainer::HandleActiveWidgetDeactivated(UNeuroBaseActivableWidget* DeactivatedWidget)
{
	if (ensure(DeactivatedWidget == DisplayedWidget) && MySwitcher.IsValid() && MySwitcher->GetActiveWidgetIndex() > 0)
	{
		DisplayedWidget->OnDeactivated().RemoveAll(this);
		SetSwitcherIndex(MySwitcher->GetActiveWidgetIndex() - 1);
	}
}

void UNeuroActivatableWidgetContainer::OnWidgetRebuilt()
{
	Super::OnWidgetRebuilt();
	if (!IsDesignTime())
	{
		HandleActiveIndexChanged(0);
	}
}

TSharedRef<SWidget> UNeuroActivatableWidgetContainer::RebuildWidget()
{
	MyOverlay = SNew(SOverlay)
	   + SOverlay::Slot()
	   [
		  SAssignNew(MySwitcher, SWidgetSwitcher)
	   ];
	
	MySwitcher->AddSlot() [ SNullWidget::NullWidget ];

	return MyOverlay.ToSharedRef();
}

void UNeuroActivatableWidgetContainer::RemoveWidget(UNeuroBaseActivableWidget* WidgetToRemove)
{
	if (WidgetToRemove)
	{
		RemoveWidget(*WidgetToRemove);
	}
}

void UNeuroActivatableWidgetContainer::RemoveWidget(UNeuroBaseActivableWidget& WidgetToRemove)
{
	if (&WidgetToRemove == DisplayedWidget)
	{
		if (WidgetToRemove.IsActive())
		{
			WidgetToRemove.DeactivateWidget();
		}
	}
	else if (TSharedPtr<SWidget> CachedWidget = WidgetToRemove.GetCachedWidget())
	{
		ReleaseWidget(CachedWidget.ToSharedRef());
	}
	else
	{
		WidgetList.Remove(&WidgetToRemove);
	}
}

void UNeuroActivatableWidgetContainer::ClearWidgets()
{
	SetSwitcherIndex(0);
}

void UNeuroActivatableWidgetContainer::RegisterInstanceInternal(UNeuroBaseActivableWidget& NewWidget)
{
	if (ensure(!WidgetList.Contains(&NewWidget)))
	{
		WidgetList.Add(&NewWidget);
		OnWidgetAddedToList(NewWidget);
	}
}

void UNeuroActivatableWidgetContainer::ReleaseWidget(const TSharedRef<SWidget>& WidgetToRelease)
{
	if (UNeuroBaseActivableWidget* ActivatableWidget = NeuroActivatableWidgetFromSlate(WidgetToRelease))
	{
		WidgetList.Remove(ActivatableWidget);
	}
	
	MySwitcher->RemoveSlot(WidgetToRelease);
}

void UNeuroActivatableWidgetContainer::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	MyOverlay.Reset();
	MySwitcher.Reset();
	WidgetList.Reset();
	
}

void UNeuroActivableWidgetContainer_Stack::OnWidgetAddedToList(UNeuroBaseActivableWidget& AddedWidget)
{
	if (MySwitcher.IsValid())
	{
		MySwitcher->AddSlot() [ AddedWidget.TakeWidget() ];
		SetSwitcherIndex(MySwitcher->GetNumWidgets() - 1);
	}
}



