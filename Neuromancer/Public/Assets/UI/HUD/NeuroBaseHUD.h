// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/HUD.h"
#include "NeuroBaseHUD.generated.h"

class UNeuroBaseActivableWidget;
class ULocalPlayer;
class UNeuroBaseLayout;
class UNeuroBaseWidget;


USTRUCT(BlueprintType)
struct FNeuroWidgetClassArray
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TArray<TSubclassOf<UNeuroBaseActivableWidget>> WidgetClasses;
};

UCLASS()
class NEUROMANCER_API ANeuroBaseHUD : public AHUD
{
	GENERATED_BODY()
	

	
public:
	UFUNCTION(BlueprintPure, Category = "UI")
	UNeuroBaseLayout* GetLayout() const { return Layout; }
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
protected:
	// Should be put in a widget attribute set, but work fine here for prototyping
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TMap<FGameplayTag, FNeuroWidgetClassArray> BaseWidgetToActivatePerLayer;
	
	virtual void BeginPlay() override;
	void AddLayoutToViewport(const ULocalPlayer* LocalPlayer, UNeuroBaseLayout* NewLayout);
	void RemoveLayoutFromViewport(const ULocalPlayer* LocalPlayer, UNeuroBaseLayout* LayoutToRemove);
	
	void CreateLayoutWidget(ULocalPlayer* LocalPlayer);
	TSubclassOf<UNeuroBaseLayout> GetLayoutWidgetClass(ULocalPlayer* LocalPlayer) const;
private:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSoftClassPtr<UNeuroBaseLayout> LayoutClass;
	
	UPROPERTY(VisibleInstanceOnly, Category="Debug", meta=(AllowPrivateAccess=true))
	TObjectPtr<UNeuroBaseLayout> Layout;
};
