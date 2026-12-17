// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "ConvexVolume.h"
#include "NeuroBaseGameplayTags.h"
#include "Assets/AbilitySystem/NeuroAbilitySet.h"
#include "Assets/AbilitySystem/NeuroPauseAbilitySystemComponent.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Assets/NeuralPause/AbilityTask_NeuralPlanning.h"
#include "Assets/NeuralPause/States/NeuroNeuralState.h"
#include "Assets/StateMachines/NeuroBaseStateMachine.h"
#include "Assets/UI/Widget/NeuralPause/NeuroAbilityListEntry.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Manager/PC/NeuroPlayerController.h"

// Sets default values for this component's properties
UNeuralPauseManagerComponent::UNeuralPauseManagerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

ANeuroCharacter* UNeuralPauseManagerComponent::GetCharacterOwner() const
{
	return Cast<ANeuroCharacter>(GetOwner());
}

ACameraTrigger* UNeuralPauseManagerComponent::GetActiveCamera() const
{
	return GetCharacterOwner()->GetPlayerState<APlayerStateNeuro>()->GetActiveCamera();
}

TArray<TScriptInterface<IHackable>> UNeuralPauseManagerComponent::FindTargetedActors() const
{
	TArray<TScriptInterface<IHackable>> FoundActors;
	
	ACameraTrigger* CurrentActiveCamera = GetActiveCamera();
	if (!CurrentActiveCamera)
	{
		return TArray<TScriptInterface<IHackable>>();
	}
	
	if (!CurrentActiveCamera->FindTargetableActorsInSight(FoundActors))
	{
		return TArray<TScriptInterface<IHackable>>();
	}
	
	return FoundActors;
}

void UNeuralPauseManagerComponent::ActivateTargetableUI()
{
	for (TScriptInterface<IHackable> TargetableActor : TargetableActors)
	{
		//TargetableActor->SetTargetMarkerVisible(true);
	}
}

TArray<FAbilityEntry> UNeuralPauseManagerComponent::FindUsableHackingAbilities() const
{
	check(CurrentHackableTarget);
	TArray<FAbilityEntry> Result;
	
	if (UsableAbilitiesTags.Num() <= 0)
		return Result;
	
	if (UNeuroPauseAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
		{
			const FGameplayTagContainer& Tags = Spec.GetDynamicSpecSourceTags();

			FGameplayTag FoundHackableAbility;
			for (const FGameplayTag& Tag : Tags)
			{
				if (Tag.MatchesAnyExact(UsableAbilitiesTags))
				{
					FoundHackableAbility = Tag;
				}
			}
			
			if (!FoundHackableAbility.IsValid())
				continue;

			if (const UNeuroBaseGameplayAbility* NeuroAbility = Cast<UNeuroBaseGameplayAbility>(Spec.Ability))
			{
				FAbilityEntry& Entry = Result.AddDefaulted_GetRef();
				Entry.AbilityHandle = Spec.Handle;
				Entry.AbilityName = NeuroAbility->GetAbilityName();
			}
		}
	}
	
	return Result;
}

void UNeuralPauseManagerComponent::SetOwningTask(UAbilityTask_NeuralPlanning* InTask)
{
	OwningTask = InTask;
}

void UNeuralPauseManagerComponent::CleanPlanning()
{
	UnSelectCurrentTarget();
	TargetableActors.Reset();
	CurrentAbilitySpecHandle = FGameplayAbilitySpecHandle();
	CurrentTargetIndex = -1;
}


void UNeuralPauseManagerComponent::DoNeuralPauseNavigation(const float NavigationValue) const
{
	UNeuroNeuralState* CurrState = Cast<UNeuroNeuralState>(ManagerPhase->GetCurrentState());
	if (!CurrState)
	{
		return;
	}
	
	if (NavigationValue > 0.f)
	{
		CurrState->HandleNextTargetInput();
	} else
	{
		CurrState->HandlePrevTargetInput();
	}
}

void UNeuralPauseManagerComponent::DoNeuralPauseCancel() const
{
	UNeuroNeuralState* CurrState = Cast<UNeuroNeuralState>(ManagerPhase->GetCurrentState());
	if (!CurrState)
	{
		return;
	}
	
	CurrState->HandleBackInput();
}

void UNeuralPauseManagerComponent::DoNeuralPauseConfirm() const
{
	UNeuroNeuralState* CurrState = Cast<UNeuroNeuralState>(ManagerPhase->GetCurrentState());
	if (!CurrState)
	{
		return;
	}
	
	CurrState->HandleConfirmInput();
}

void UNeuralPauseManagerComponent::SelectNextTarget()
{
	if (CurrentTargetIndex < 0)
	{
		SetCurrentTargetIndex(0);
		return;
	}

	const int32 NextIndex = (CurrentTargetIndex + 1) % TargetableActors.Num();
	SetCurrentTargetIndex(NextIndex);
}

void UNeuralPauseManagerComponent::SelectPrevTarget()
{
	if (CurrentTargetIndex < 0)
	{
		SetCurrentTargetIndex(0);
		return;
	}
	const int32 NumTarget = TargetableActors.Num();
	const int32 NextIndex = (CurrentTargetIndex - 1 + NumTarget) % NumTarget;
	SetCurrentTargetIndex(NextIndex);
}

void UNeuralPauseManagerComponent::ConfirmSelectedTarget() const
{
	if (!CurrentHackableTarget)
		return;
	
	ManagerPhase->RequestTransition(BaseGameplayTags::GameplayAbility_NeuralPause_NeuralStep_SelectingAbility);
}


void UNeuralPauseManagerComponent::ConfirmSelectedAbility()
{
	OnNeuralPlanningCompleted();
}

void UNeuralPauseManagerComponent::OnNeuralPlanningCompleted()
{
	OnPlanningCompleted.Broadcast(CurrentHackableTarget, CurrentAbilitySpecHandle);
	K2_OnNeuralPlanningCompleted(CurrentHackableTarget, CurrentAbilitySpecHandle);
}

void UNeuralPauseManagerComponent::OnNeuralPlanningCancelled()
{
	if (!ManagerPhase)
	{
		return;
	}
	
	OnPlanningCancelled.Broadcast();
	K2_OnNeuralPlanningCancelled();
}


void UNeuralPauseManagerComponent::SetCurrentTargetIndex(int32 InCurrentTargetIndex)
{
	if (TargetableActors.IsValidIndex(InCurrentTargetIndex) && InCurrentTargetIndex != CurrentTargetIndex)
	{
		UnSelectCurrentTarget();
		CurrentTargetIndex = InCurrentTargetIndex;
		SelectCurrentTarget();
	}
}

void UNeuralPauseManagerComponent::SetCurrentAbilitySpecHandle(const FGameplayAbilitySpecHandle& InAbilitySpecHandle)
{
	CurrentAbilitySpecHandle = InAbilitySpecHandle;
}

void UNeuralPauseManagerComponent::SelectCurrentTarget()
{
	if (const TScriptInterface<IHackable> Target = TargetableActors[CurrentTargetIndex])
	{
		CurrentHackableTarget = Target;
		UsableAbilitiesTags = CurrentHackableTarget->GetSupportedHackTags();
		CurrentHackableTarget->SetTargetMarkerVisible(true);
		if (UNeuroTargetMarker* TargetMarker = CurrentHackableTarget->GetTargetMarker())
		{
			TargetMarker->SetSelected(true);
		}
	}
}

void UNeuralPauseManagerComponent::UnSelectCurrentTarget()
{
	if (CurrentHackableTarget)
	{
		UsableAbilitiesTags.Reset();
		CurrentHackableTarget->SetTargetMarkerVisible(false);
		if (UNeuroTargetMarker* TargetMarker = CurrentHackableTarget->GetTargetMarker())
		{
			TargetMarker->SetSelected(false);
		}
		
		CurrentHackableTarget = nullptr;
	}
}


// Called when the game starts
void UNeuralPauseManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	check(HackingAbilities)
	
	if (UNeuroBaseAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		HackingAbilities->GiveToAbilitySystem(ASC, nullptr, GetOwner());
	}
	
	ManagerPhase->Initialize(this);
}



