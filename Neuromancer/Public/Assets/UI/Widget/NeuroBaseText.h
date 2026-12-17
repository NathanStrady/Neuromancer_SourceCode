// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "NeuroBaseText.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroBaseText : public UNeuroBaseWidget
{
	GENERATED_BODY()
	
public :
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Config | Text")
	FText Text;
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Config | Text")
	FSlateFontInfo FontInfo;
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Config | Text")
	FSlateColor Color;
    
	UFUNCTION(BlueprintCallable, Category="Config | Text")
	void UpdateTextAndFont(FText newText, FSlateFontInfo const& info, FSlateColor textColor);
    
	UFUNCTION(BlueprintCallable, Category="Config | Text")
	bool SyncTextAndFont();
    
	UFUNCTION(BlueprintCallable, Category="Config | Text")
	void UpdateText(FText newText);
    
	UFUNCTION(BlueprintCallable, Category="Config | Text")
	void UpdateTextFont(FSlateFontInfo newFont, FSlateColor newColor);
    
	virtual void SynchronizeProperties() override;
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock;
    
	virtual void NativeConstruct() override;
    

};
