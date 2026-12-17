// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/NeuroBaseActivableWidget.h"

#include "Slate/SObjectWidget.h"

UNeuroBaseActivableWidget::UNeuroBaseActivableWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}



void UNeuroBaseActivableWidget::ActivateWidget()
{
	if (!bIsActive)
	{
		InternalProcessActivation();
	}

}

void UNeuroBaseActivableWidget::DeactivateWidget()
{
	if (bIsActive)
	{
		InternalProcessDeactivation();
	}
}

void UNeuroBaseActivableWidget::ApplyDesiredFocusTarget() const
{
	if (UWidget* DesiredFocusTarget = GetDesiredFocusTarget())
	{
		DesiredFocusTarget->SetFocus();
	}
}

UWidget* UNeuroBaseActivableWidget::NativeGetDesiredFocusTarget() const
{
	UWidget* DesiredFocusTarget = GetDesiredFocusWidget();
	if (!DesiredFocusTarget)
		return nullptr;
	
	return DesiredFocusTarget;
}

void UNeuroBaseActivableWidget::InternalProcessActivation()
{
	bIsActive = true;
	NativeOnActivated();
}

void UNeuroBaseActivableWidget::InternalProcessDeactivation()
{
	bIsActive = false;
	NativeOnDeactivated();
}

void UNeuroBaseActivableWidget::NativeOnActivated()
{
	if (bSetVisibilityOnActivated)
	{
		SetVisibility(ActivatedVisibility);
	}
	
	ApplyDesiredInputConfig();
	OnActivated().Broadcast();
}

void UNeuroBaseActivableWidget::NativeOnDeactivated()
{
	if (bSetVisibilityOnDeactivated)
	{
		SetVisibility(DeactivatedVisibility);
	}
	

	if (APlayerController* PC = GetOwningPlayer())
	{
		const FInputModeGameOnly GameOnlyMode;
		PC->SetInputMode(GameOnlyMode);
		PC->SetShowMouseCursor(false);
	}
	
	OnDeactivated().Broadcast();
}

void UNeuroBaseActivableWidget::OnWidgetRebuilt()
{
	Super::OnWidgetRebuilt();
	TSharedPtr<SObjectWidget> GCWidget = MyGCWidget.Pin();
	if (GCWidget.IsValid() && !GCWidget->GetMetaData<FNeuroActivatableSlateMetadata>().IsValid())
	{
		GCWidget->AddMetadata(MakeShared<FNeuroActivatableSlateMetadata>());
	}
}

void UNeuroBaseActivableWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UNeuroBaseActivableWidget::NativeDestruct()
{
	Super::NativeDestruct();
}


void UNeuroBaseActivableWidget::ApplyDesiredInputConfig() const
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC)
		return;
	
	
	const FInputModeGameOnly GameOnlyMode;
	const FInputModeGameAndUI GameAndUIMode;
	const FInputModeUIOnly UIOnlyMode;
	switch (InputConfig.InputMode)
	{
	case ENeuroWidgetInputMode::Game:
		PC->SetInputMode(GameOnlyMode);
		PC->SetShowMouseCursor(false);
		return;
	case ENeuroWidgetInputMode::GameAndUI:
		PC->SetInputMode(GameAndUIMode);
		PC->SetShowMouseCursor(InputConfig.bShowMouseCursor);
		return;
	case ENeuroWidgetInputMode::UI:
		PC->SetInputMode(UIOnlyMode);
		PC->SetShowMouseCursor(InputConfig.bShowMouseCursor);
		return;
	default:
		return;
	}
}

UWidget* UNeuroBaseActivableWidget::GetDesiredFocusTarget() const
{
	return NativeGetDesiredFocusTarget();
}


