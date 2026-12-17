// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/NeuralPause/NeuroTargetMarker.h"

#include "Components/Image.h"

void UNeuroTargetMarker::SetMarkerBrush(const FSlateBrush& NewBrush)
{
	CurrentBrush = NewBrush;
	SyncImageStyle();
}

void UNeuroTargetMarker::SetSelected(const bool bSelected)
{
	SetMarkerBrush(bSelected ? SelectMarkerStyle : DeselectMarkerStyle);
	OnSelectionChanged(bSelected);
}

void UNeuroTargetMarker::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	#if WITH_EDITOR
		if (IsDesignTime())
		{
			SyncPreviewStyle();
			return;
		}
	#endif
	
	SyncImageStyle();
}

void UNeuroTargetMarker::NativeConstruct()
{
	Super::NativeConstruct();
	SyncImageStyle();
}

void UNeuroTargetMarker::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetSelected(false);
}

void UNeuroTargetMarker::OnSelectionChanged(bool bSelected)
{
	K2_OnSelectionChanged(bSelected);
}

void UNeuroTargetMarker::SyncImageStyle() const
{
	if (!MarkerIcon)
		return;
	
	MarkerIcon->SetBrush(CurrentBrush);
}

#if WITH_EDITOR
void UNeuroTargetMarker::SyncPreviewStyle() const
{
	if (!MarkerIcon)
		return;

	switch (PreviewSelectionStyle)
	{
	case EPreviewSelectionStyle::STYLE_SELECT:
		MarkerIcon->SetBrush(SelectMarkerStyle);
		break;
	case EPreviewSelectionStyle::STYLE_DESELECT:
	default:
		MarkerIcon->SetBrush(DeselectMarkerStyle);
		break;
	}
}
#endif
