// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NeuroBaseStateMachine.h"
#include "UObject/Object.h"
#include "NeuroBaseState.generated.h"

UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced)
class NEUROMANCER_API UNeuroBaseState : public UObject
{
	GENERATED_BODY()
	
public:
	virtual void OnEnter();
	virtual void OnExit();
	
	virtual void InitializeState(UNeuroBaseStateMachine* InContext);
	
	UFUNCTION(BlueprintPure, Category=State)
	FGameplayTag GetStateTag() const { return StateTag; }
	
	UFUNCTION(BlueprintPure, Category=State)
	UNeuroBaseStateMachine* GetContext() const { return Context; }
	
	UFUNCTION(BlueprintCallable, Category=State)
	void SetContext(UNeuroBaseStateMachine* InContext) { Context = InContext; }
	
	bool CanTransitionTo(FGameplayTag& To) const;
	
	void SwitchState(UNeuroBaseState* NewState);
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=State)
	FGameplayTag StateTag;
	
	UPROPERTY(EditDefaultsOnly, Category="State|Transitions")
	FGameplayTagContainer AllowedTransitions;
	
	UPROPERTY()
	TObjectPtr<UNeuroBaseStateMachine> Context = nullptr;
	
	UFUNCTION(BlueprintImplementableEvent, DisplayName="On Enter", Category=State)
	void K2_OnEnter();

	UFUNCTION(BlueprintImplementableEvent, DisplayName="On Exit", Category=State)
	void K2_OnExit();
	
private:
	bool IsTransitionAllowed(FGameplayTag& To) const;

};
