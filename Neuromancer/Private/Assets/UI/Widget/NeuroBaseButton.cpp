#include "Assets/UI/Widget/NeuroBaseButton.h"

#include "Assets/UI/Widget/NeuroBaseText.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/ButtonSlot.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/OverlaySlot.h"
#include "Components/SizeBox.h"
#include "Components/VerticalBoxSlot.h"

void UNeuroBaseButton::SetSelectedInternal(bool bNewSelected, bool bBroadcast)
{
    if (bSelected == bNewSelected)
        return;
    
    bSelected = bNewSelected;
    if (bSelected)
    {
        NativeOnSelected(bBroadcast);
    } else
    {
        NativeOnDeselected(bBroadcast);
    }
}

void UNeuroBaseButton::NativeConstruct()
{
    Super::NativeConstruct();
    
    ButtonTextHAlignment = HAlign_Center;
    ButtonTextVAlignment = VAlign_Center;
    SetIsFocusable(true);
    
    Button->OnClicked.AddDynamic(this, &UNeuroBaseButton::OnButtonClicked);
    Button->OnPressed.AddDynamic(this, &UNeuroBaseButton::OnButtonPressed);
    Button->OnReleased.AddDynamic(this, &UNeuroBaseButton::OnButtonReleased);
    Button->OnHovered.AddDynamic(this, &UNeuroBaseButton::OnButtonHovered);
    Button->OnUnhovered.AddDynamic(this, &UNeuroBaseButton::OnButtonUnhovered);
    
    SyncTextAndFont();
    SyncBorderStyle();
    SyncImageStyle();
    SyncButtonStyle();
    SyncSizeBoxStyle();
}

FReply UNeuroBaseButton::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    const FKey Key = InKeyEvent.GetKey();

    if (Key == EKeys::Enter ||
        Key == EKeys::SpaceBar ||
        Key == EKeys::Gamepad_FaceButton_Bottom)
    {
        OnButtonPressed();

        return FReply::Handled();
    }

    return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

FReply UNeuroBaseButton::NativeOnKeyUp(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    const FKey Key = InKeyEvent.GetKey();

    if (Key == EKeys::Enter ||
        Key == EKeys::SpaceBar ||
        Key == EKeys::Gamepad_FaceButton_Bottom)
    {
        OnButtonReleased();
        OnButtonClicked();

        return FReply::Handled();
    }

    return Super::NativeOnKeyUp(InGeometry, InKeyEvent);
}


void UNeuroBaseButton::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
    Super::NativeOnAddedToFocusPath(InFocusEvent);
    Select();
}

void UNeuroBaseButton::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
    Super::NativeOnRemovedFromFocusPath(InFocusEvent);
    Deselect();
}




void UNeuroBaseButton::SynchronizeProperties()
{
    Super::SynchronizeProperties();
    SyncTextAndFont();
    SyncBorderStyle();
    SyncImageStyle();
    SyncButtonStyle();
    SyncSizeBoxStyle();
}

bool UNeuroBaseButton::SyncTextAndFont()
{
    if (ButtonTextBlock)
    {
        ButtonTextBlock->UpdateTextAndFont(ButtonText, ButtonTextFont, ButtonTextColor);

        if (UButtonSlot* ButtonSlot = Cast<UButtonSlot>(ButtonTextBlock->Slot))
        {
            ButtonSlot->SetHorizontalAlignment(ButtonTextHAlignment);
            ButtonSlot->SetVerticalAlignment(ButtonTextVAlignment);
        } else if (UVerticalBoxSlot* VerticalSlot = Cast<UVerticalBoxSlot>(ButtonTextBlock->Slot))
        {
            VerticalSlot->SetHorizontalAlignment(ButtonTextHAlignment);
            VerticalSlot->SetVerticalAlignment(ButtonTextVAlignment);
        } else if ( UHorizontalBoxSlot* HorizontalSlot = Cast<UHorizontalBoxSlot>(ButtonTextBlock->Slot))
        {
            HorizontalSlot->SetHorizontalAlignment(ButtonTextHAlignment);
            HorizontalSlot->SetVerticalAlignment(ButtonTextVAlignment);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("The slot of the text block button is not a button slot, can't align the text properly."));
        }
        return true;
    }

    return false;
}

bool UNeuroBaseButton::SyncSizeBoxStyle()
{
    if (ButtonSizeBox)
    {
        ButtonSizeBox->SetHeightOverride(ButtonHeight);
        ButtonSizeBox->SetWidthOverride(ButtonWidth);
        return true;
    }

    return false;
}

bool UNeuroBaseButton::SyncButtonStyle()
{
    if (Button)
    {
        Deselect();
        return true;
    }

    return false;
}

bool UNeuroBaseButton::SyncBorderStyle()
{
    if (ButtonBackground)
    {
        ButtonBackground->SetBrush(ButtonBorderBrush);
        return true;
    }

    UE_LOG(LogTemp, Warning, TEXT("Can't assign the border style : the border widget does not exist."))
    return false;
}

bool UNeuroBaseButton::SyncImageStyle()
{
    if (!ButtonImage) return true; // Optional component, not an error
    
    ButtonImage->SetBrush(ButtonImageBrush);

    if (UButtonSlot* ButtonSlot = Cast<UButtonSlot>(ButtonImage->Slot))
    {
        ButtonSlot->SetHorizontalAlignment(ButtonImageHAlignment);
        ButtonSlot->SetVerticalAlignment(ButtonImageVAlignment);
    }
    else if (UVerticalBoxSlot* VerticalSlot = Cast<UVerticalBoxSlot>(ButtonImage->Slot))
    {
        VerticalSlot->SetHorizontalAlignment(ButtonImageHAlignment);
        VerticalSlot->SetVerticalAlignment(ButtonImageVAlignment);
    }
    else if (UOverlaySlot* OverlaySlot = Cast<UOverlaySlot>(ButtonImage->Slot))
    {
        OverlaySlot->SetHorizontalAlignment(ButtonImageHAlignment);
        OverlaySlot->SetVerticalAlignment(ButtonImageVAlignment);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Slot of the button image is not an overlay slot : can't assign the alignment properly."));
        return false;
    }
    
    return true;
}

void UNeuroBaseButton::OnButtonClicked()
{
    OnClickedEvent.Broadcast();
    K2_OnButtonClicked();
}

void UNeuroBaseButton::OnButtonPressed()
{
    OnPressedEvent.Broadcast();
    Select();
    K2_OnButtonPressed();
}

void UNeuroBaseButton::OnButtonReleased()
{
    Button->SetStyle(ButtonSelectedStyle);
    OnReleasedEvent.Broadcast();
    Deselect();
    K2_OnButtonReleased();
}

void UNeuroBaseButton::OnButtonHovered()
{
    OnHoveredEvent.Broadcast();
    Select();
    K2_OnButtonHovered();
}

void UNeuroBaseButton::OnButtonUnhovered()
{
    OnUnhoveredEvent.Broadcast();
    Deselect();
    K2_OnButtonUnhovered();
}

void UNeuroBaseButton::NativeOnSelected(bool bBroadcast)
{
    K2_OnSelected();
    if (bBroadcast)
    {
        OnIsSelectedChanged().Broadcast(true);
        OnSelectedChangedBase.Broadcast(this, true);
    }
    Select();
}

void UNeuroBaseButton::NativeOnDeselected(bool bBroadcast)
{
    K2_OnDeselected();
    if (bBroadcast)
    {
        OnIsSelectedChanged().Broadcast(false);
        OnSelectedChangedBase.Broadcast(this, false);
    }
    Deselect();
}

void UNeuroBaseButton::UpdateSizeBox(float Height, float Width)
{
    ButtonWidth = Width;
    ButtonHeight = Height;
    SyncSizeBoxStyle();
}

void UNeuroBaseButton::UpdateText(FText NewText)
{
    ButtonText = NewText;
    SyncTextAndFont();
}

void UNeuroBaseButton::UpdateTextAndFont(FText NewText, FSlateFontInfo NewFont, FSlateColor NewColor)
{
    ButtonText = NewText;
    ButtonTextFont = NewFont;
    ButtonTextColor = NewColor;
    SyncTextAndFont();
}

void UNeuroBaseButton::UpdateTextAlignment(TEnumAsByte<EHorizontalAlignment> NewHAlignment,
    TEnumAsByte<EVerticalAlignment> NewVAlignment)
{
    ButtonTextHAlignment = NewHAlignment;
    ButtonTextVAlignment = NewVAlignment;
    SyncTextAndFont();
}

void UNeuroBaseButton::UpdateButtonStyle(FButtonStyle NewSelectedStyle, FButtonStyle NewDeselectedStyle)
{
    ButtonSelectedStyle = NewSelectedStyle;
    ButtonDeselectedStyle = NewDeselectedStyle;
    SyncButtonStyle();
}

void UNeuroBaseButton::UpdateImageStyle(FSlateBrush NewImageBrush)
{
    ButtonImageBrush = NewImageBrush;
    SyncImageStyle();
}

void UNeuroBaseButton::UpdateImageAlignment(TEnumAsByte<EHorizontalAlignment> NewHAlignment,
    TEnumAsByte<EVerticalAlignment> NewVAlignment)
{
    ButtonImageHAlignment = NewHAlignment;
    ButtonImageVAlignment = NewVAlignment;
    SyncImageStyle();
}

bool UNeuroBaseButton::Select()
{
    if (Button)
    {
        Button->SetStyle(ButtonSelectedStyle);
        return true;
    }

    return false;
}

bool UNeuroBaseButton::Deselect()
{
    if (Button)
    {
        Button->SetStyle(ButtonDeselectedStyle);
        return true;
    }

    return false;
}