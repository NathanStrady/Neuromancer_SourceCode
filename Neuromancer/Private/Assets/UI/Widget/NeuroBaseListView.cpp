// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/UI/Widget/NeuroBaseListView.h"

#include "Assets/UI/Widget/NeuroButtonTableRow.h"

UNeuroBaseListView::UNeuroBaseListView(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	SetVisibilityInternal(ESlateVisibility::Visible);
	bEnableScrollAnimation = true;
}

void UNeuroBaseListView::SetEntrySpacing(float InEntrySpacing)
{
	SetHorizontalEntrySpacing(InEntrySpacing);
	SetVerticalEntrySpacing(InEntrySpacing);
}

void UNeuroBaseListView::SetEntryWidgetClass(const TSubclassOf<UUserWidget> InClass)
{
	EntryWidgetClass = InClass;
}

UUserWidget& UNeuroBaseListView::OnGenerateEntryWidgetInternal(UObject* Item,
	TSubclassOf<UUserWidget> DesiredEntryClass, const TSharedRef<STableViewBase>& OwnerTable)
{
	if (DesiredEntryClass->IsChildOf<UNeuroBaseButton>())
	{
		return GenerateTypedEntry<UUserWidget, SNeuroButtonTableRow<UObject*>>(DesiredEntryClass, OwnerTable);
	}
	return GenerateTypedEntry(DesiredEntryClass, OwnerTable);
}
