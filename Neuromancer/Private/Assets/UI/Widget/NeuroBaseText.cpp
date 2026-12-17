// Fill out your copyright notice in the Description page of Project Settings.

#include "Assets/UI/Widget/NeuroBaseText.h"

#include "Components/TextBlock.h"

void UNeuroBaseText::NativeConstruct()
{
	Super::NativeConstruct();
	SyncTextAndFont();
}

void UNeuroBaseText::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	SyncTextAndFont();
}


// Update Text and Font
void UNeuroBaseText::UpdateTextAndFont(FText newText, FSlateFontInfo const& info, FSlateColor textColor)
{
	Text = newText;
	FontInfo = info;
	Color = textColor;
	SyncTextAndFont();
}

// Update the text and font when changed in the editor
bool UNeuroBaseText::SyncTextAndFont()
{
	if (TextBlock)
	{
		TextBlock->SetText(Text);
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(Color);
		return true;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Can't synchronise properly, the base text block is not instantiate."));
	return false;
}

// Update the text only
void UNeuroBaseText::UpdateText(FText newText)
{
	Text = newText;
	SyncTextAndFont();
}

// Update the font and the color of the text
void UNeuroBaseText::UpdateTextFont(FSlateFontInfo newFont, FSlateColor newColor)
{
	FontInfo = newFont;
	Color = newColor;
	SyncTextAndFont();
}
