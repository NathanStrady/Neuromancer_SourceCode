// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "NeuroNeuralAbilityList.generated.h"

struct FAbilityEntry;
class USizeBox;
class UNeuroAbilityListEntry;
struct FNeuroHackingAbilityEntry;
class UNeuroBaseListView;


UCLASS()
class NEUROMANCER_API UNeuroNeuralAbilityList : public UNeuroBaseWidget
{
	GENERATED_BODY()
	
	
public:
	void PopulateAbilities(TArray<FAbilityEntry>& InAbilitiesToShow);
	void RebuildEntries();
	void RefreshAbilities() const;
	void ClearAbilities();

	
	virtual void NativeEntriesPopulated();
	virtual void NativeCleanEntries();
	
	virtual void SynchronizeProperties() override;	
protected:
	UPROPERTY(EditDefaultsOnly, meta=(BindWidget))
	TObjectPtr<UNeuroBaseListView> AbilityListView;
	
	UPROPERTY(EditDefaultsOnly, meta=(BindWidget))
	TObjectPtr<USizeBox> AbilityListSizeBox;
	
	UPROPERTY(EditAnywhere, Category="Config|Scrollbar")
	ESlateVisibility ScrollbarVisibility = ESlateVisibility::Hidden;
	
	UPROPERTY(EditAnywhere, Category="Config|SizeBox")
	float WidthOverride;
	
	UPROPERTY(EditAnywhere, Category="Config|SizeBox")
	float HeightOverride;
	
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

private:
	void SyncScrollBarStyle() const;
	void SyncSizeBoxStyle() const;
	
	UPROPERTY()
	TArray<TObjectPtr<UNeuroAbilityListEntry>> Entries;
};
