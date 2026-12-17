// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Manager/GM/GameModeMaster.h"
#include "GameModeNeuro.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API AGameModeNeuro : public AGameModeMaster
{
	GENERATED_BODY()
	
public:
#pragma region Camera
	/// Set the camera to a player.
	UFUNCTION(BlueprintCallable, Category="Camera", meta=(ToolTip="Set the camera to a player."))
	bool SetPlayerCamera(ANeuroCharacter* Character, ACameraTrigger* Camera, 
		float BlendTime, EViewTargetBlendFunction BlendMode); 
	
	/// Set the camera to the player during spawn time.
	UFUNCTION(BlueprintCallable, Category="Camera", meta=(ToolTip="/// Set the camera to the player during spawn time."))
	void SetFirstCamera(APlayerController* NewPlayer);
#pragma endregion ;
};
