// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Templates/SubclassOf.h"
#include "UObject/Object.h"
#include "NeuroBaseStateMachine.generated.h"

class UNeuroBaseState;


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStateMachineActivated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStateMachineDeactivated);

UCLASS(Blueprintable, DefaultToInstanced, EditInlineNew, Abstract)
class NEUROMANCER_API UNeuroBaseStateMachine : public UObject
{
	GENERATED_BODY()

public:
	UNeuroBaseStateMachine(FObjectInitializer const& ObjectInitializer); 
	
	UFUNCTION(BlueprintPure, Category="State Machine")
	UObject* GetInstigator() const { return Instigator; }
	
	UFUNCTION(BlueprintCallable, Category="State Machine")
	void SetInstigator(UObject* InInstigator) { Instigator = InInstigator; }
	
	void Initialize(UObject* InInstigator);
	void Activate();
	void Deactivate();
	
	
	UNeuroBaseState* RequestTransition(FGameplayTag NewStateTag) const;
	
	UFUNCTION(BlueprintPure, Category="State Machine")
	UNeuroBaseState* GetCurrentState() const { return CurrentState; }
	
	void SetCurrentState(UNeuroBaseState* InCurrentState) { CurrentState = InCurrentState; }
	
	UFUNCTION(BlueprintCallable)
	UNeuroBaseState* FindStateByTag(const FGameplayTag& Tag) const;
	
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnStateChanged, FGameplayTag NewState);
	FOnStateChanged OnStateChanged;
	
	FOnStateMachineActivated OnStateMachineActivated;
	FOnStateMachineDeactivated OnStateMachineDeactivated;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category="State Machine")
	FGameplayTag InitialStateTag;

	UPROPERTY(EditDefaultsOnly, Instanced, Category="State Machine")
	TArray<TObjectPtr<UNeuroBaseState>> States;
	
	UFUNCTION(BlueprintImplementableEvent, Category="State Machine", meta=(DisplayName="On State Machine Started"))
	void K2_OnStateMachinedActivated();
	
	UFUNCTION(BlueprintImplementableEvent, Category="State Machine", meta=(DisplayName="On State Machine Ended"))
	void K2_OnStateMachineDeactivated();
	
	void InternalStateMachineActivation();
	void InternalStateMachineDeactivation();
	
	virtual void NativeOnStateMachineActivated();
	virtual void NativeOnStateMachineDeactivated();

private:
	UPROPERTY(VisibleInstanceOnly, meta=(AllowPrivateAccess=true), Category="Debug")
	TObjectPtr<UNeuroBaseState> CurrentState;
	
	UPROPERTY()
	TObjectPtr<UObject> Instigator;
};
