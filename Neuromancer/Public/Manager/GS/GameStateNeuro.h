// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Manager/GS/GameStateMaster.h"
#include "GameStateNeuro.generated.h"

struct FGameplayTag;
class ACameraTrigger;
/**
 * 
 */
UCLASS()
class NEUROMANCER_API AGameStateNeuro : public AGameStateMaster
{
	GENERATED_BODY()
	
public:
#pragma region Player Camera
	/// Finds the first camera matching the specified gameplay tag.
	/// @param Tag Gameplay tag used to identify the camera.
	/// @return The first matching camera, or nullptr if none is found.
	UFUNCTION(BlueprintCallable, Category="Player Camera", meta=(ToolTip="Look for a specific camera using a gameplay tag"))
	ACameraTrigger* FindCameraByTag(FGameplayTag& Tag);
#pragma endregion
};
