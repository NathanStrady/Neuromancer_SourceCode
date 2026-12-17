// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Assets/UI/Widget/NeuralPause/NeuroAbilityListEntry.h"
#include "Components/ActorComponent.h"
#include "NeuralPauseManagerComponent.generated.h"


class UAbilityTask_NeuralPlanning;
class UNeuroNeuralPauseStateMachine;
class UNeuroBaseAbilitySystemComponent;
class UAttributeSet;
class ACameraTrigger;
class ANeuroCharacter;
class UNeuroBaseStateMachine;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlanningCompleted, const TScriptInterface<IHackable>&, ConfirmedTarget, const FGameplayAbilitySpecHandle&, ConfirmedAbility);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlanningCancelled);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEUROMANCER_API UNeuralPauseManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UNeuralPauseManagerComponent();
	
	virtual void BeginPlay() override;
	
	ANeuroCharacter* GetCharacterOwner() const;
	
	UNeuroPauseAbilitySystemComponent* GetAbilitySystemComponent() const { return GetCharacterOwner()->NeuroAbilitySystemComponent; } 
	
	ACameraTrigger* GetActiveCamera() const;
	
	void DoNeuralPauseNavigation(const float NavigationValue) const;
	void DoNeuralPauseCancel() const;
	void DoNeuralPauseConfirm() const;
	
	UFUNCTION(BlueprintCallable, Category=NeuralPause)
	void SetCurrentTargetIndex(int32 InActiveTargetIndex);
	
	UFUNCTION(BlueprintCallable, Category=NeuralPause)
	void SetCurrentAbilitySpecHandle(const FGameplayAbilitySpecHandle& InAbilitySpecHandle);
	
	void ConfirmSelectedTarget() const;
	void ConfirmSelectedAbility();
	
#pragma region TargetActors
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNeuroAbilitySet> HackingAbilities;
	
	UFUNCTION(BlueprintPure)
	TArray<TScriptInterface<IHackable>> GetTargetableActors() const { return TargetableActors; }
	
	UFUNCTION(BlueprintCallable)
	void SetTargetableActors(const TArray<TScriptInterface<IHackable>>& InTargetableActors) { TargetableActors = InTargetableActors; };
	
	UFUNCTION(BlueprintPure)
	TArray<TScriptInterface<IHackable>> FindTargetedActors() const;
	
	void SelectNextTarget();
	void SelectPrevTarget();
	
	void OnNeuralPlanningCompleted();
	void OnNeuralPlanningCancelled();
	
	FOnPlanningCompleted OnPlanningCompleted;
	FOnPlanningCancelled OnPlanningCancelled;
	
protected:
	UPROPERTY()
	TScriptInterface<IHackable> CurrentHackableTarget;
	
	FGameplayAbilitySpecHandle CurrentAbilitySpecHandle;
	
	void ActivateTargetableUI();
	
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="On Neural Planning Confirmed"))
	void K2_OnNeuralPlanningCompleted(const TScriptInterface<IHackable>& HackableTarget, const FGameplayAbilitySpecHandle AbilitySpecHandle);
	
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="On Neural Planning Cancelled"))
	void K2_OnNeuralPlanningCancelled();

private:
	UPROPERTY()
	int32 CurrentTargetIndex = -1;
	
	UPROPERTY(VisibleInstanceOnly, meta=(AllowPrivateAccess=true))
	TArray<TScriptInterface<IHackable>> TargetableActors;
	
	UPROPERTY(VisibleInstanceOnly, meta=(AllowPrivateAccess=true))
	FGameplayTagContainer UsableAbilitiesTags;
#pragma endregion
	
#pragma region Abilities 
public:
	UFUNCTION(BlueprintPure)
	TArray<FAbilityEntry> FindUsableHackingAbilities() const;
#pragma endregion
	
	UNeuroBaseStateMachine* GetManagerPhase() const { return ManagerPhase; }
	
	void SetOwningTask(UAbilityTask_NeuralPlanning* InTask);
	void CleanPlanning();
	void SelectCurrentTarget();
	void UnSelectCurrentTarget();

protected:
	UPROPERTY(EditDefaultsOnly, Instanced)
	TObjectPtr<UNeuroBaseStateMachine> ManagerPhase;
	
private:
	UPROPERTY(VisibleInstanceOnly)
	TWeakObjectPtr<UAbilityTask_NeuralPlanning> OwningTask;
};
