// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/HitResult.h"
#include "Engine/TimerHandle.h"
#include "UObject/Interface.h"
#include "FireMode.generated.h"

class ABaseWeapon;
// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType)
class UFireMode : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class NEUROMANCER_API IFireMode
{
	GENERATED_BODY()

public:
	/// Executes a shot.
	/// @param Weapon The weapon performing the shot.
	/// @return True if the shot was successfully executed.
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Shoot", meta=(ToolTip = "Event fire when the player shoot."))
	bool TriggerPressed(ABaseWeapon* Weapon, FHitResult& Hit);
	
	/// Called when the player releases the fire button.
	/// Useful for stopping automatic fire or cancelling burst sequences.
	/// @param Weapon The weapon that was firing.
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Shoot", meta=(ToolTip = "Event fire when the player stop shooting."))
	bool TriggerReleased(ABaseWeapon* Weapon);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Shoot", meta=(ToolTip = "Function that handle shooting."))
	bool Fire(ABaseWeapon* Weapon);
};
