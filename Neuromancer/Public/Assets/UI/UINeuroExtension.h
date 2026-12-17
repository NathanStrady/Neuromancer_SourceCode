// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UINeuroExtension.generated.h"

class UNeuroBaseActivableWidget;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UUINeuroExtension : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "UI", meta = (DeterminesOutputType = "WidgetClass"))
	static UNeuroBaseActivableWidget* PushContentToLayer_ForPlayer(APlayerController* PlayerController, FGameplayTag LayerName, TSubclassOf<UNeuroBaseActivableWidget> WidgetClass);

	UFUNCTION(BlueprintCallable, Category = "UI")
	static void PopContentFromLayer_ForPlayer(APlayerController* PlayerController, UNeuroBaseActivableWidget* WidgetToRemove);
	
};
