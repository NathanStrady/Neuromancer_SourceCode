// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MovementComponentPrimaryDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UMovementComponentPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:

#pragma region Movement
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	float MaxWalkSpeed = 600.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	float MaxWalkSpeedCrouched = 300.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	float MaxAcceleration = 2048.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	float BrakingDecelerationWalking = 2048.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	float GroundFriction = 8.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	bool bOrientRotationToMovement = true;

#pragma endregion


#pragma region Jump

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Jump")
	float JumpZVelocity = 420.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Jump")
	float GravityScale = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Jump")
	float AirControl = 0.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Jump")
	float FallingLateralFriction = 0.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Jump")
	int32 JumpMaxCount = 1;
#pragma endregion


#pragma region Rotation
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Rotation")
	float RotationRateYaw = 500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Rotation")
	float RotationRatePitch = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Rotation")
	float RotationRateRoll = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Rotation")
	bool bUseControllerDesiredRotation = false;
#pragma endregion


#pragma region Crouch
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Crouch")
	float CrouchedHalfHeight = 40.f;
#pragma endregion
	
};
