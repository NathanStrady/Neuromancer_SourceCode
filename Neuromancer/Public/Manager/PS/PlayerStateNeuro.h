// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Assets/Actors/Trigger/CameraTrigger.h"
#include "Manager/PS/PlayerStateMaster.h"
#include "PlayerStateNeuro.generated.h"

#pragma region Delegates 
class UNeuroBaseAbilitySystemComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCameraChanged,
                                             ACameraTrigger*, OldCamera, ACameraTrigger*, NewCamera);
#pragma endregion


/**
 * 
 */
UCLASS()
class NEUROMANCER_API APlayerStateNeuro : public APlayerStateMaster
{
	GENERATED_BODY()
	
#pragma region Camera State
public:
	UFUNCTION(BlueprintCallable, Category="Camera")
	bool SetActiveCamera(ACameraTrigger* Camera);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Camera")
	ACameraTrigger* GetActiveCamera();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Camera")
	ACameraTrigger* GetPreviousCamera();
	UNeuroBaseAbilitySystemComponent* GetBaseAbilitySystemComponent() const;

	UPROPERTY(BlueprintAssignable, Category="Camera Event")
	FOnCameraChanged OnCameraChangedDelegate;
protected:
	UPROPERTY(EditAnywhere, Category="Camera")
	TObjectPtr<ACameraTrigger> ActiveCamera;
	
	UPROPERTY(EditAnywhere, Category="Camera")
	TObjectPtr<ACameraTrigger> PreviousCamera;
#pragma endregion
};
