// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "NeuroTargetMarker.generated.h"

class UImage;

UENUM(BlueprintType)
enum class EPreviewSelectionStyle : uint8
{
	STYLE_SELECT UMETA(DisplayName="Select"),
	STYLE_DESELECT UMETA(DisplayName="Deselect"),
	STYLE_HOVERED UMETA(DisplayName="Hovered"),
	STYLE_UNHOVERED UMETA(DisplayName="Unhovered"),
};

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroTargetMarker : public UNeuroBaseWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Neural Pause|Target Marker")
	void SetMarkerBrush(const FSlateBrush& NewBrush);
	
	UFUNCTION(BlueprintCallable, Category = "Neural Pause|Target Marker")
	void SetSelected(bool bSelected);
	
	virtual void SynchronizeProperties() override;
	
	void OnSelectionChanged(bool bSelected);
protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnInitialized() override;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> MarkerIcon;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Config|Marker")
	FSlateBrush SelectMarkerStyle;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Config|Marker")
	FSlateBrush DeselectMarkerStyle;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Config|Preview")
	EPreviewSelectionStyle PreviewSelectionStyle;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Neural Pause|Target Marker", meta=(DisplayName="On Selection Changed"))
	void K2_OnSelectionChanged(bool bSelected);

private:
	void SyncImageStyle() const;
	
	#if WITH_EDITOR
		void SyncPreviewStyle() const;
	#endif
	
	FSlateBrush CurrentBrush;
};
