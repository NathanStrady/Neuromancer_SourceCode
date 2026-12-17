// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/NeuralPause/States/NeuroNeuralState_SelectAbility.h"

#include "NeuroBaseGameplayTags.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Assets/UI/HUD/NeuroBaseHUD.h"
#include "Assets/UI/Widget/NeuroBaseLayout.h"
#include "Assets/UI/Widget/NeuralPause/NeuroNeuralAbilityList.h"
#include "Assets/UI/Widget/NeuralPause/NeuroNeuralPauseUIWidget.h"

// Rewrite if time
void UNeuroNeuralState_SelectAbility::OnEnter()
{
	if (const UNeuralPauseManagerComponent* Manager = GetNeuralManager())
	{
		TArray<FAbilityEntry> Abilities = Manager->FindUsableHackingAbilities();
		const APlayerController* PC = Cast<APlayerController>(Manager->GetCharacterOwner()->GetController());
		
		// Rewrite if time
		if (const UNeuroBaseLayout* Layout = PC->GetHUD<ANeuroBaseHUD>()->GetLayout())
		{
			if (UNeuroNeuralPauseUIWidget* NeuralUIWidget = Layout->FindWidgetOfClass<UNeuroNeuralPauseUIWidget>(BaseGameplayTags::UI_Layer_GameAndUi))
			{
				if (UNeuroNeuralAbilityList* AbilityList = NeuralUIWidget->GetActiveAbilityList())
				{
					AbilityList->PopulateAbilities(Abilities);
				}
				
				NeuralUIWidget->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
				if (UWidget* FocusTarget = NeuralUIWidget->GetDesiredFocusTarget())
				{
					FocusTarget->SetFocus();
				}
			}
		}
	}
	
	Super::OnEnter();
}

// Rewrite if time (currently ok for a prototype even if it's reaaaally ugly)
void UNeuroNeuralState_SelectAbility::OnExit()
{
	if (const UNeuralPauseManagerComponent* Manager = GetNeuralManager())
	{
		if (const ACharacter* CharacterOwner = Manager->GetCharacterOwner())
		{
			if (IsValid(CharacterOwner->GetController()))
			{
				if (const APlayerController* PC = Cast<APlayerController>(CharacterOwner->GetController()))
				{
					if (ANeuroBaseHUD* HUD = PC->GetHUD<ANeuroBaseHUD>())
					{
						if (const UNeuroBaseLayout* Layout = HUD->GetLayout())
						{
							if (UNeuroNeuralPauseUIWidget* NeuralUIWidget = Layout->FindWidgetOfClass<UNeuroNeuralPauseUIWidget>(BaseGameplayTags::UI_Layer_Game))
							{
								if (UNeuroNeuralAbilityList* AbilityList = NeuralUIWidget->GetActiveAbilityList())
								{
									AbilityList->ClearAbilities();
								}

								NeuralUIWidget->SetVisibility(ESlateVisibility::Collapsed);
							}
						}
					}
				}
			}
		}
	}

	Super::OnExit();
}

void UNeuroNeuralState_SelectAbility::HandleBackInput()
{
	if (!Context)
		return;
	
	UNeuroBaseState* State = Context->RequestTransition(BaseGameplayTags::GameplayAbility_NeuralPause_NeuralStep_SelectingTarget);
	if (!State)
	{
		
	}
}
