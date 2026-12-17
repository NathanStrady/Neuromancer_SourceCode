// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroBaseWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "Preferences/PhysicsAssetEditorOptions.h"
#include "NeuroBaseButton.generated.h"

class USizeBox;
class UBorder;
class UOverlay;
class UVerticalBox;
class UButton;
class UImage;
class UNeuroBaseText;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSelectedStateChangedBase, class UNeuroBaseButton*, Button, bool, Selected);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnButtonBaseClicked, class UNeuroBaseButton*, Button);
UCLASS()
class NEUROMANCER_API UNeuroBaseButton : public UNeuroBaseWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
	

public:
	DECLARE_EVENT(UNeuroBaseButton, FNeuroButtonEvent);
	FNeuroButtonEvent& OnClicked()
	{
		return OnClickedEvent;
	}

	FNeuroButtonEvent& OnPressed()
	{
		return OnPressedEvent;
	}

	FNeuroButtonEvent& OnReleased()
	{
		return OnReleasedEvent;
	}

	FNeuroButtonEvent& OnHovered()
	{
		return OnHoveredEvent;
	}

	FNeuroButtonEvent& OnUnhovered()
	{
		return OnUnhoveredEvent;
	}
	
	DECLARE_EVENT_OneParam(UNeuroBaseButton, FOnIsSelectedChanged, bool);
	FOnIsSelectedChanged& OnIsSelectedChanged() const { return OnIsSelectedChangedEvent; }
	void SetSelectedInternal(bool bNewSelected, bool bBroadcast = false);
	
	bool GetSelected() const { return bSelected; } 
	
private:
	mutable FNeuroButtonEvent OnClickedEvent;
	mutable FNeuroButtonEvent OnPressedEvent;
	mutable FNeuroButtonEvent OnReleasedEvent;
	mutable FNeuroButtonEvent OnHoveredEvent;
	mutable FNeuroButtonEvent OnUnhoveredEvent;
	mutable FOnIsSelectedChanged OnIsSelectedChangedEvent;
	
	uint8 bSelected:1;
	
	protected:
#pragma region Bind Widgets
    
    UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
    TObjectPtr<USizeBox> ButtonSizeBox;

    UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
    TObjectPtr<UBorder> ButtonBackground;

    UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
    TObjectPtr<UOverlay> ButtonOverlay;

    UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
    TObjectPtr<UVerticalBox> ButtonContainer;
    
    UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
    TObjectPtr<UImage> ButtonImage;

    UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
    TObjectPtr<UNeuroBaseText> ButtonTextBlock;

    UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
    TObjectPtr<UButton> Button;
    
#pragma endregion Bind Widgets
    
    virtual void NativeConstruct() override;
	
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual FReply NativeOnKeyUp(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

#pragma region Sync Functions

    
    virtual bool SyncTextAndFont();

    virtual bool SyncSizeBoxStyle();

    virtual bool SyncButtonStyle();

    virtual bool SyncBorderStyle();

    virtual bool SyncImageStyle();
    
#pragma endregion Sync Functions

#pragma region Implementable Events
public:
	UFUNCTION()
	virtual void OnButtonClicked();
	
	UFUNCTION()
	virtual void OnButtonPressed();
	
	UFUNCTION()
	virtual void OnButtonReleased();
	
	UFUNCTION()
	virtual void OnButtonHovered();
	
	UFUNCTION()
	virtual void OnButtonUnhovered();
	
protected:
	virtual void NativeOnSelected(bool bBroadcast);
	virtual void NativeOnDeselected(bool bBroadcast);
	
	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Selected Changed"))
	FOnSelectedStateChangedBase OnSelectedChangedBase;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Clicked"))
	FOnButtonBaseClicked OnButtonBaseClicked;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Hovered"))
	FOnButtonBaseClicked OnButtonBaseHovered;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Unhovered"))
	FOnButtonBaseClicked OnButtonBaseUnhovered;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Focused"))
	FOnButtonBaseClicked OnButtonBaseFocused;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Unfocused"))
	FOnButtonBaseClicked OnButtonBaseUnfocused;;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Selected"))
	FOnButtonBaseClicked OnButtonBaseSelected;

	UPROPERTY(BlueprintAssignable, Category = "Events", meta = (AllowPrivateAccess = true, DisplayName = "On Unselected"))
	FOnButtonBaseClicked OnButtonBaseUnselected;
	
    // Called when the button is clicked. Can be overridden in Blueprint for custom behavior.
    UFUNCTION(BlueprintImplementableEvent, Category = Events, meta=(DisplayName="On Button Clicked"))
    void K2_OnButtonClicked();
	
	UFUNCTION(BlueprintImplementableEvent, Category = CommonButton, meta = (DisplayName = "On Selected"))
	void K2_OnSelected();

	UFUNCTION(BlueprintImplementableEvent, Category = CommonButton, meta = (DisplayName = "On Deselected"))
	void K2_OnDeselected();
	
    // Called when the button is pressed down. Can be overridden in Blueprint for custom behavior.
    UFUNCTION(BlueprintImplementableEvent, Category = Events, meta=(DisplayName="On Button Pressed"))
    void K2_OnButtonPressed();

    // Called when the button is released. Can be overridden in Blueprint for custom behavior.
	UFUNCTION(BlueprintImplementableEvent, Category = Events, meta=(DisplayName="On Button Released"))
    void K2_OnButtonReleased();

    // Called when the cursor hovers over the button. Can be overridden in Blueprint for custom behavior.
    // Base behaviour activate the default select style of the default button of unreal.
	UFUNCTION(BlueprintImplementableEvent, Category = Events, meta=(DisplayName="On Button Hovered"))
    void K2_OnButtonHovered();

    // Called when the cursor stops hovering over the button. Can be overridden in Blueprint for custom behavior.
    // Base behaviour activate the default deselect style of the default button of unreal.
	UFUNCTION(BlueprintImplementableEvent, Category = Events, meta=(DisplayName="On Button Unhovered"))
    void K2_OnButtonUnhovered();
#pragma endregion Implementable Events
	

	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;

public:
	virtual void SynchronizeProperties() override;
	
	
#pragma region Variables
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Config | Size")
    float ButtonWidth;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Config | Size")
    float ButtonHeight;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Button Selected Style")
    FButtonStyle ButtonSelectedStyle;
	
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Button Deselected Style")
    FButtonStyle ButtonDeselectedStyle;
	
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Image")
    FSlateBrush ButtonImageBrush;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Image")
    TEnumAsByte<EHorizontalAlignment> ButtonImageHAlignment;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Image")
    TEnumAsByte<EVerticalAlignment> ButtonImageVAlignment;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Config | Border Brush")
    FSlateBrush ButtonBorderBrush;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Text")
    FText ButtonText;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Text")
    FSlateFontInfo ButtonTextFont;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Text")
    FSlateColor ButtonTextColor;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Text")
    TEnumAsByte<EHorizontalAlignment> ButtonTextHAlignment;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Text")
    TEnumAsByte<EVerticalAlignment> ButtonTextVAlignment;
#pragma endregion
    
#pragma region Update Functions
    UFUNCTION(BlueprintCallable)
    void UpdateSizeBox(float Height, float Width);

    UFUNCTION(BlueprintCallable)
    void UpdateText(FText NewText);
    
    UFUNCTION(BlueprintCallable)
    void UpdateTextAndFont(FText NewText, FSlateFontInfo NewFont, FSlateColor NewColor);

    UFUNCTION(BlueprintCallable)
    void UpdateTextAlignment(TEnumAsByte<EHorizontalAlignment> NewHAlignment = HAlign_Fill, TEnumAsByte<EVerticalAlignment> NewVAlignment = VAlign_Fill);
    
    UFUNCTION(BlueprintCallable)
    void UpdateButtonStyle(FButtonStyle NewSelectedStyle, FButtonStyle NewDeselectedStyle);

    UFUNCTION(BlueprintCallable)
    void UpdateImageStyle(FSlateBrush NewImageBrush);

    UFUNCTION(BlueprintCallable)
    void UpdateImageAlignment(TEnumAsByte<EHorizontalAlignment> NewHAlignment = HAlign_Fill, TEnumAsByte<EVerticalAlignment> NewVAlignment = VAlign_Fill);
#pragma endregion
    
#pragma region Button Events
    UFUNCTION(BlueprintCallable)
    bool Select();

    UFUNCTION(BlueprintCallable)
    bool Deselect();
#pragma endregion
	
private:

};
