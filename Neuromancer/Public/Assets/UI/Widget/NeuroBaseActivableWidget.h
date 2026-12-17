// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "NeuroBaseActivableWidget.generated.h"

UENUM(BlueprintType)
enum class ENeuroWidgetInputMode : uint8
{
	Default,
	Game,
	UI,
	GameAndUI
};

USTRUCT(BlueprintType)
struct FNeuroWidgetInputConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ENeuroWidgetInputMode InputMode = ENeuroWidgetInputMode::Default;
	
	UPROPERTY(EditAnywhere)
	bool bShowMouseCursor = false;
};

class FNeuroActivatableSlateMetadata : public ISlateMetaData
{
public:
	SLATE_METADATA_TYPE(FNeuroActivatableSlateMetadata, ISlateMetaData);
};


UCLASS()
class NEUROMANCER_API UNeuroBaseActivableWidget : public UNeuroBaseWidget
{
	GENERATED_BODY()

public:
	UNeuroBaseActivableWidget(const FObjectInitializer& ObjectInitializer);
	
	UPROPERTY(EditDefaultsOnly)
	bool bAutoActivate= false;
	
	bool IsActive() const { return bIsActive; }
	void ActivateWidget();
	void DeactivateWidget();
	
	
	void ApplyDesiredFocusTarget() const;
	virtual void ApplyDesiredInputConfig() const;

	UFUNCTION(BlueprintCallable, Category = ActivatableWidget)
	UWidget* GetDesiredFocusTarget() const;
	
	FSimpleMulticastDelegate& OnActivated() const { return OnActivatedEvent; }
	FSimpleMulticastDelegate& OnDeactivated() const { return OnDeactivatedEvent; }

protected:
	UPROPERTY(EditDefaultsOnly, Category="Input")
	FNeuroWidgetInputConfig InputConfig;
	
	UPROPERTY(BlueprintReadOnly, Category = ActivatableWidget, meta = (AllowPrivateAccess = true))
	bool bIsActive = false;
	
	virtual UWidget* NativeGetDesiredFocusTarget() const;
	
	void InternalProcessActivation();
	void InternalProcessDeactivation();
	virtual void NativeOnActivated();
	virtual void NativeOnDeactivated();
	void OnWidgetRebuilt() override;
	
	UPROPERTY(EditAnywhere, Category = Activation, meta = (InlineEditConditionToggle = "ActivatedVisibility"))
	bool bSetVisibilityOnActivated = false;

	UPROPERTY(EditAnywhere, Category = Activation, meta = (EditCondition = "bSetVisibilityOnActivated"))
	ESlateVisibility ActivatedVisibility = ESlateVisibility::SelfHitTestInvisible;

	UPROPERTY(EditAnywhere, Category = Activation, meta = (InlineEditConditionToggle = "DeactivatedVisibility"))
	bool bSetVisibilityOnDeactivated = false;

	UPROPERTY(EditAnywhere, Category = Activation, meta = (EditCondition = "bSetVisibilityOnDeactivated"))
	ESlateVisibility DeactivatedVisibility = ESlateVisibility::Collapsed;
	
public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
private:
	mutable FSimpleMulticastDelegate OnActivatedEvent;
	mutable FSimpleMulticastDelegate OnDeactivatedEvent;
};
