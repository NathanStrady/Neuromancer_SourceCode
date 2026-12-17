// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ListView.h"
#include "NeuroBaseListView.generated.h"

class UNeuroBaseButton;
class UVerticalBox;


UCLASS()
class NEUROMANCER_API UNeuroBaseListView : public UListView
{
	GENERATED_BODY()
	
public:
	UNeuroBaseListView(const FObjectInitializer& ObjectInitializer);
	
	void SetEntrySpacing(float InEntrySpacing);
	void SetEntryWidgetClass(TSubclassOf<UUserWidget> InClass);
	
protected:
	virtual UUserWidget& OnGenerateEntryWidgetInternal(UObject* Item, TSubclassOf<UUserWidget> DesiredEntryClass, const TSharedRef<STableViewBase>& OwnerTable) override;
};
