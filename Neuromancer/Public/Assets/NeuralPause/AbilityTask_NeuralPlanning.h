// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Assets/AbilitySystem/Abilities/NeuroBaseGameplayAbility.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "AbilityTask_NeuralPlanning.generated.h"


class UNeuralPauseManagerComponent;
class UNeuroBaseGameplayAbility;
class ANeuroCharacter;

USTRUCT(BlueprintType)
struct FNeuralPlannedAction
{
	GENERATED_USTRUCT_BODY();
	
public:
	TScriptInterface<IHackable> GetHackableActorInterface() const { return TargetActor; }
	AActor* GetTargetActor() const { return Cast<AActor>(TargetActor.GetObject()); }
	FGameplayAbilitySpecHandle GetAbilityToUse() const { return AbilityToUse; }

protected:
	friend class UAbilityTask_NeuralPlanning;
	
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	TScriptInterface<IHackable> TargetActor = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	FGameplayAbilitySpecHandle AbilityToUse;
	
	bool IsPlanningComplete() const { return TargetActor != nullptr && AbilityToUse.IsValid(); }
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnNeuralPlanningTaskCompleted, const FNeuralPlannedAction&, PlannedAction);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(
	FOnNeuralPlanningTaskCancelled
);


UCLASS()
class NEUROMANCER_API UAbilityTask_NeuralPlanning : public UAbilityTask
{
	GENERATED_UCLASS_BODY()
	
public:
	UPROPERTY(BlueprintAssignable)
	FOnNeuralPlanningTaskCompleted OnNeuralPlanningTaskCompleted;
 
	UPROPERTY(BlueprintAssignable)
	FOnNeuralPlanningTaskCancelled OnNeuralPlanningTaskCancelled;
	
	UFUNCTION(BlueprintCallable, meta=(DisplayName="Create Neural Planning Task And Wait", 
		DefaultToSelf="OwningAbility", HidePin="OwningAbility",
		BlueprintInternalUseOnly="true"))
	static UAbilityTask_NeuralPlanning* CreateNeuralPlanningTaskAndWait(UGameplayAbility* OwningAbility);
	
	virtual void ExternalCancel() override;
	virtual void OnDestroy(bool bInOwnerFinished) override;
	
	UNeuralPauseManagerComponent* GetNeuralManagerComponent() const
	{
		return Cast<ANeuroCharacter>(GetAvatarActor())->NeuroNeuralPauseManagerComponent;
	};
	

	
protected:
	virtual void Activate() override;
	

private:
	UFUNCTION()
	void HandlePlanningCompleted(const TScriptInterface<IHackable>& InActor, const FGameplayAbilitySpecHandle& InAbility);
	
	UFUNCTION()
	void HandlePlanningCancelled();
	
	FNeuralPlannedAction CurrentPlannedAction;
};
