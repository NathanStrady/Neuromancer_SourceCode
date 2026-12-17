// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/AbilitySystem/Attributes/NeuroBaseAttributeSet.h"
#include "Assets/UI/Widget/NeuroBaseWidget.h"
#include "NeuroPlayerVitals.generated.h"

struct FOnAttributeChangeData;
class UProgressBar;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroPlayerVitals : public UNeuroBaseWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void UpdateHealthPercent() const;
	
	UFUNCTION(BlueprintCallable)
	void UpdateActionPointPercent() const;

protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
    TObjectPtr<UProgressBar> HealthBar; 
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UProgressBar> ActionPointBar; 
	
	UPROPERTY(BlueprintReadOnly, Category="Player Vitals|Attributes")
	float Health; 
	
	UPROPERTY(BlueprintReadOnly, Category="Player Vitals|Attributes")
	float MaxHealth;
	
	UPROPERTY(BlueprintReadOnly, Category="Player Vitals|Attributes")
	float ActionPoint;
	
	UPROPERTY(BlueprintReadOnly, Category="Player Vitals|Attributes")
	float MaxActionPoint;
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	void HandleActionPointChanged(const FOnAttributeChangeData& Data);
	
private:
	UPROPERTY()
	TWeakObjectPtr<UAbilitySystemComponent> CachedASC;
};
