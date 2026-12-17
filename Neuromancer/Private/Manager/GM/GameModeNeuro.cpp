// Fill out your copyright notice in the Description page of Project Settings.

#include "Manager/GM/GameModeNeuro.h"

#include "GameplayTagContainer.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Camera/CameraActor.h"
#include "Manager/GS/GameStateNeuro.h"
#include "Manager/PS/PlayerStateNeuro.h"

#pragma region LOG CATEGORY
DEFINE_LOG_CATEGORY_STATIC(LogNeuroGameMode, Log, All);
#pragma endregion

bool AGameModeNeuro::SetPlayerCamera(ANeuroCharacter* Character, ACameraTrigger* Camera, float BlendTime,
										   EViewTargetBlendFunction BlendMode)
{
	if (!Character || !Camera)
	{
		UE_LOG(LogNeuroGameMode, Warning, TEXT("SetPlayerCamera: Character or Camera is null."));
		return false;
	}

	APlayerStateNeuro* PS = Character->GetPlayerState<APlayerStateNeuro>();
	if (!PS)
	{
		UE_LOG(LogNeuroGameMode, Warning, TEXT("SetPlayerCamera: No NeuroPlayerState found on %s."), *Character->GetName());
		return false;
	}
	
	PS->SetActiveCamera(Camera);
	return true;
}

void AGameModeNeuro::SetFirstCamera(APlayerController* NewPlayer)
{
	ANeuroCharacter* Character = Cast<ANeuroCharacter>(NewPlayer->GetPawn());
	if (!Character)
	{
		UE_LOG(LogNeuroGameMode, Warning, TEXT("PostLogin: No NeuroCharacter found on PlayerController."));
		return;
	}

	APlayerStateNeuro* PS = Character->GetPlayerState<APlayerStateNeuro>();
	if (!PS)
	{
		UE_LOG(LogNeuroGameMode, Warning, TEXT("PostLogin: No NeuroPlayerState found on %s."), *Character->GetName());
		return;
	}
	
	AGameStateNeuro* GS = GetGameState<AGameStateNeuro>();
	if (!GS)
	{
		return; 
	}
	
	FGameplayTag StartTag = FGameplayTag::RequestGameplayTag(FName("Camera.Start"));
	if (!StartTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("FindCameraByTagName: invalid tag [%s]"), *StartTag.ToString());
		return;
	}
	
	ACameraTrigger* StartingCamera = GS->FindCameraByTag(StartTag);
	SetPlayerCamera(Character, StartingCamera, 0.f, VTBlend_Linear);
}
