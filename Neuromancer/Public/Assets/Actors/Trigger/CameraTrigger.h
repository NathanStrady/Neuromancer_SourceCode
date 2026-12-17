// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Camera/PlayerCameraManager.h"
#include "CameraTrigger.generated.h"

class UCameraComponent;
class UBoxComponent;


/**
 * 
 */
UCLASS()
class NEUROMANCER_API ACameraTrigger : public AActor
{
	GENERATED_BODY()
	
public:
#pragma region Constructors/Destructors
	ACameraTrigger();
#pragma endregion
	
#pragma region Refs
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera")
	TObjectPtr<UCameraComponent> CameraComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Trigger") 
	TObjectPtr<UBoxComponent> TriggerBox;
#pragma endregion
	
#pragma region Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Tags")
	FGameplayTagContainer CameraTags;
#pragma endregion
	
	/// Max distance this camera can detect actors at
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Sight")
	float SightRadius = 2500.f;

	/// Half-angle of the detection cone in degrees (0 = dead ahead only, 90 = full hemisphere)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Sight" , meta=(Units="Degrees"))
	float SightHalfAngleDegrees = 90.f;
	
	UFUNCTION(BlueprintCallable, Category = "Camera|Sight")
	bool FindTargetableActorsInSight(TArray<TScriptInterface<IHackable>>& OutHackable) const;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Sight|Debug")
	bool bDrawSightDebug = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Sight|Debug")
	FColor SightDebugColor = FColor::Cyan;
	
	virtual void Tick(float DeltaTime) override;
	
	#if WITH_EDITOR
		virtual bool ShouldTickIfViewportsOnly() const override;
	#endif
protected:
	/// Assign the camera to an actor.
	UFUNCTION(BlueprintCallable, Category="Camera", meta=(ToolTip="Assign the camera to an actor"))
	bool AssignCamera(AActor* OtherActor);
	

private:
	void DrawSightDebugVisualization() const;
};
