// Fill out your copyright notice in the Description page of Project Settings.

#include "Manager/PS/PlayerStateNeuro.h"
#include "Assets/Actors/Trigger/CameraTrigger.h"
#include "Camera/CameraActor.h"
#include "Manager/PC/NeuroPlayerController.h"

bool APlayerStateNeuro::SetActiveCamera(ACameraTrigger* Camera)
{
	if (!Camera) return false;
	
	if (Camera == ActiveCamera)
	{
		UE_LOG(LogTemp, Warning, TEXT("Camera already active."));
		return false;
	}

	APlayerController* PC = GetPlayerController();
	if (!PC) return false;
	
	if (ActiveCamera)
		PreviousCamera = ActiveCamera;

	PC->SetViewTarget(Camera);
	ActiveCamera = Camera;
	OnCameraChangedDelegate.Broadcast(PreviousCamera, ActiveCamera);
	return true;
}

ACameraTrigger* APlayerStateNeuro::GetActiveCamera()
{
	return ActiveCamera;
}

ACameraTrigger* APlayerStateNeuro::GetPreviousCamera()
{
	return PreviousCamera;
}

UNeuroBaseAbilitySystemComponent* APlayerStateNeuro::GetBaseAbilitySystemComponent() const
{
	ANeuroCharacter* OwningCharacter = Cast<ANeuroCharacter>(GetPawn());
	if (!OwningCharacter) return nullptr;
	return OwningCharacter->NeuroAbilitySystemComponent;
}
