// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Widget.h"
#include "NeuroActivatableWidgetContainer.generated.h"

class SOverlay;
class SBox;
struct FGameplayTag;
class UNeuroBaseActivableWidget;

UCLASS(Abstract)
class NEUROMANCER_API UNeuroActivatableWidgetContainer : public UWidget
{
	GENERATED_BODY()

public:
	template <typename ActivatableWidgetT = UNeuroBaseActivableWidget>
	ActivatableWidgetT* AddWidget(TSubclassOf<UNeuroBaseActivableWidget> ActivatableWidgetClass)
	{
		return Cast<ActivatableWidgetT>(AddWidgetInternal(ActivatableWidgetClass));
	}
	
	
	UNeuroBaseActivableWidget* GetActiveWidget() const ;
	void RemoveWidget(UNeuroBaseActivableWidget& WidgetToRemove);
	
	const TArray<UNeuroBaseActivableWidget*>& GetWidgetList() const { return  WidgetList; }
	
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;
	void ClearWidgets();
protected:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UNeuroBaseActivableWidget>> WidgetList;
	
	UPROPERTY(Transient)
	TObjectPtr<UNeuroBaseActivableWidget> DisplayedWidget;
	
	virtual void OnWidgetAddedToList(UNeuroBaseActivableWidget& AddedWidget) { unimplemented(); }
	
	void SetSwitcherIndex(int32 TargetIndex);
	void HandleActiveIndexChanged(int32 ActiveWidgetIndex);
	void HandleActiveWidgetDeactivated(UNeuroBaseActivableWidget* DeactivatedWidget);
	virtual void OnWidgetRebuilt() override;
	virtual TSharedRef<SWidget> RebuildWidget() override;
	
	TSharedPtr<SOverlay> MyOverlay;
	TSharedPtr<SWidgetSwitcher> MySwitcher;
	bool bRemoveWidgetPostTransition = false;
private:
	UNeuroBaseActivableWidget* AddWidgetInternal(TSubclassOf<UNeuroBaseActivableWidget> ActivatableWidgetClass);
	void RemoveWidget(UNeuroBaseActivableWidget* WidgetToRemove);
	void RegisterInstanceInternal(UNeuroBaseActivableWidget& NewWidget);
	void ReleaseWidget(const TSharedRef<SWidget>& WidgetToRelease);
	
	bool bRemoveDisplayedWidgetPostSwitch = false;
};

UCLASS(Blueprintable)
class NEUROMANCER_API UNeuroActivableWidgetContainer_Stack : public UNeuroActivatableWidgetContainer
{
	GENERATED_BODY()
	
protected:
	virtual void OnWidgetAddedToList(UNeuroBaseActivableWidget& AddedWidget) override;
};
