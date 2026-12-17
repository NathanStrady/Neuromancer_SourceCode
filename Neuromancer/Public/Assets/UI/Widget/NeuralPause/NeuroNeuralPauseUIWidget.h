// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/UI/Widget/NeuroBaseActivableWidget.h"
#include "NeuroNeuralPauseUIWidget.generated.h"

class UNeuroNeuralAbilityList;
class UHorizontalBox;
class UNeuroBaseListView;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroNeuralPauseUIWidget : public UNeuroBaseActivableWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure)
	UNeuroNeuralAbilityList* GetActiveAbilityList() const { return NeuralAbilityListView; }

protected:
	UPROPERTY(EditDefaultsOnly, meta=(BindWidget))
	TObjectPtr<UCanvasPanel> NeuralLayout; 
	
	UPROPERTY(EditDefaultsOnly, meta=(BindWidget))
	TObjectPtr<UNeuroNeuralAbilityList> NeuralAbilityListView;
};
