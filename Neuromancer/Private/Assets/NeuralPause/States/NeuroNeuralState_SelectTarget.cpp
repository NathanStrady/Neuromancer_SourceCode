// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/NeuralPause/States/NeuroNeuralState_SelectTarget.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"

void UNeuroNeuralState_SelectTarget::OnEnter()
{
	if (UNeuralPauseManagerComponent* Manager = GetNeuralManager())
	{
		if (!Manager->GetTargetableActors().Num())
		{
			const TArray<TScriptInterface<IHackable>> Actors = Manager->FindTargetedActors();
			Manager->SetTargetableActors(Actors);
			Manager->SetCurrentTargetIndex(0);
		}
	}
	
	Super::OnEnter();
}

void UNeuroNeuralState_SelectTarget::OnExit()
{
	Super::OnExit();
}

void UNeuroNeuralState_SelectTarget::HandleConfirmInput()
{
	UNeuralPauseManagerComponent* Manager = GetNeuralManager();
	if (!Manager)
		return;
	
	Manager->ConfirmSelectedTarget();
}

void UNeuroNeuralState_SelectTarget::HandleBackInput()
{
	UNeuralPauseManagerComponent* Manager = GetNeuralManager();
	if (!Manager)
		return;
	
	Manager->OnNeuralPlanningCancelled();
}

void UNeuroNeuralState_SelectTarget::HandleNextTargetInput()
{
	UNeuralPauseManagerComponent* Manager = GetNeuralManager();
	if (!Manager)
		return;
	
	Manager->SelectNextTarget();
}

void UNeuroNeuralState_SelectTarget::HandlePrevTargetInput()
{
	UNeuralPauseManagerComponent* Manager = GetNeuralManager();
	if (!Manager)
		return;
	
	Manager->SelectPrevTarget();
}
