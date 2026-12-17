// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "GameFramework/PlayerController.h"
#include "Manager/PS/PlayerStateNeuro.h"
#include "NeuroPlayerController.generated.h"

	
static constexpr float GlobalMappingContextPriority = 100000.f;

class UNeuroBaseInputConfig;
class APlayerStateMaster;
class UCameraComponent;
class APlayerStateNeuro;
class ACameraTrigger;

USTRUCT(BlueprintType)
struct FMappingContextLayer
{
	GENERATED_USTRUCT_BODY();

	FMappingContextLayer()
		: bBlocksLowerLayers(false)
	{}
	
	FMappingContextLayer(const TArray<FGameplayTag>& InContextTags, bool InBlocksLowerLayers)
		: ContextTags(InContextTags)
		, bBlocksLowerLayers(InBlocksLowerLayers)
	{}

protected:
	friend class ANeuroPlayerController;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGameplayTag> ContextTags;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bBlocksLowerLayers = false;
};

/// Neuromancer Player Controller
UCLASS()
class NEUROMANCER_API ANeuroPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void PostProcessInput(const float DeltaTime, const bool bGamePaused) override;
	
#pragma region Constructors/Destructors
	/// Constructor.
	ANeuroPlayerController();
#pragma endregion

#pragma region Getters
	/// Converts the current input into a world-space movement direction relative to the given camera orientation.
	/// @param Camera The camera whose orientation is used to compute the world-space direction.
	/// @param InputVector The 2D input vector to transform into world space.
	/// @return The world-space movement direction relative to the given camera's forward and right vectors.
	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(ToolTip="Converts the current input into a world-space direction relative to the given camera orientation."))
	FVector GetWorldDirectionFromCameraInput(UCameraComponent* Camera, const FVector2D& InputVector) const;
#pragma endregion
	
#pragma region Checkers
	/// Returns whether the movement direction lock can be engaged, based on input magnitude and camera state.
	/// @return True if the movement direction lock can be engaged, false otherwise.
	UFUNCTION(BlueprintCallable, BlueprintPure,
		meta=(ToolTip="Returns whether the movement direction lock can be engaged, based on input magnitude and camera state."))
	bool CanLockMovementDirection() const;
#pragma endregion
    
#pragma region Setters
	/// Engages or releases the movement direction lock.
	/// When engaging, captures the current input direction and freezes the world-space movement direction.
	/// @param bInMoveDirectionLock True to engage the lock, false to release it.
	UFUNCTION(BlueprintCallable,
		meta=(ToolTip="Engages or releases the movement direction lock. When engaging, freezes the world-space movement direction relative to the previous camera."))
	void SetMovementDirectionLock(bool bInMoveDirectionLock);
#pragma endregion
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Inputs")
	UNeuroBaseInputConfig* InputData;
	
	void InitializePlayerInput(UInputComponent* PlayerInputComponent);
	
	APlayerStateMaster* GetPlayerStateMaster() const;
	UNeuroBaseAbilitySystemComponent* GetBaseAbilitySystemComponent() const;

	
#pragma region Cache
	/// Cached reference to the Neuro player state.
	UPROPERTY(Transient, BlueprintReadOnly,
		meta=(ToolTip="Cached reference to the Neuro player state."))
	TObjectPtr<APlayerStateNeuro> PS;
	
	/// Currently possessed character.
	UPROPERTY(Transient, meta=(ToolTip="Reference to the currently possessed character."))
	TObjectPtr<ANeuroCharacter> PossessedPawn;

	/// Current 2D input vector from the player's movement input.
	UPROPERTY(Transient, BlueprintReadWrite, Category="Input",
	    meta=(ToolTip="Current 2D input vector from the player's movement input."))
	FVector2D CurrentMoveInput2D;

	/// Current 2D input vector from the player's look input.
	UPROPERTY(Transient, BlueprintReadWrite, Category="Input",
	    meta=(ToolTip="Current 2D input vector from the player's look input."))
	FVector2D CurrentLookInput2D;

	/// World-space movement direction frozen at the moment of a camera switch.
	/// Maintained during the movement direction lock to ensure consistent motion
	/// relative to the previous camera until the player intentionally changes direction.
	UPROPERTY(BlueprintReadWrite, Category="Input",
	    meta=(ToolTip="World-space movement direction frozen at the moment of a camera switch, maintained during the direction lock to ensure consistent motion."))
	FVector LockedMoveWorldDirection;
	
	/// Movement input direction captured at the moment of a camera switch.
	/// Used as a reference to detect intentional direction changes post-switch,
	/// by comparing it against the current input direction via dot product.
	UPROPERTY(Transient, BlueprintReadWrite, Category="Input",
	    meta=(ToolTip="Movement input direction captured at the moment of a camera switch. Used to detect intentional direction changes post-switch via dot product comparison."))
	FVector2D InitialMovementInputDirection;
#pragma endregion
	
#pragma region Parameters 
	/// Angle tolerance in degrees for detecting an intentional direction change after a camera switch.
	/// If the angle between the current and initial input direction exceeds this threshold, the direction lock is released.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
		meta=(ToolTip="Angle tolerance in degrees for detecting an intentional direction change after a camera switch. If the angle between the current and initial input direction exceeds this threshold, the direction lock is released.",
		UIMin="0", UIMax="180", ClampMin="0", ClampMax="180", ForceUnits="deg"))
	float StickAngleToleranceDeg = 25.f;

	/// Input magnitude threshold below which the input is considered released.
	/// Used to unlock movement direction after a camera switch.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
		meta=(ToolTip="Input magnitude threshold below which the input is considered released, used to unlock movement direction after a camera switch."))
	float InputReleaseThreshold = 0.1f;

	/// Input magnitude threshold above which the movement direction lock is engaged on a camera switch.
	/// Prevents the lock from triggering on negligible or accidental input.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
		meta=(ToolTip="Input magnitude threshold above which the movement direction lock is engaged on a camera switch."))
	float InputLockThreshold = 0.2f;
	
	UPROPERTY(BlueprintReadWrite)
	bool bMovementDirectionLock = false;
	
	UPROPERTY(BlueprintReadWrite)
	bool bLookDirectionLock = false;
#pragma endregion
	
#pragma region Setup & Mapping Contexts

	
	virtual void BeginPlay() override;
	
	/// Input mapping context setup 
	virtual void SetupInputComponent() override;
	
public:
	void AddMappingContext(FGameplayTag GameplayTag, UInputMappingContext* Context);
	void RemoveMappingContext(FGameplayTag GameplayTag);
	
	UFUNCTION(BlueprintCallable, Category=PlayerController)
	void PushInputMappingContextLayer(const FMappingContextLayer& Layer);
	void PushInputMappingContextLayer(const TArray<FGameplayTag>& ContextTags, bool bBlocksLowerLayers);
	
	UFUNCTION(BlueprintCallable, Category=PlayerController)
	void PopInputMappingContextLayer();
	
	UFUNCTION(BlueprintPure, Category=PlayerController)
	UInputMappingContext* FindInputMappingContext(const FGameplayTag& InputMappingContextTag) const;
	
protected:
	/// Input mapping contexts
	UPROPERTY(EditDefaultsOnly, Category ="Input|Input Mappings")
	TMap<FGameplayTag, TObjectPtr<UInputMappingContext>> MappingContextMap;
	
	UPROPERTY(EditDefaultsOnly, Category="Input|Input Mappings")
	FGameplayTag GlobalMappingContextTag;
	
	UPROPERTY(EditDefaultsOnly, Category="Input|Input Mappings")
	int MaxContextsPerLayer = 100.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Input|Input Mappings")
	float LayerPriorityStep = 100.f;

private:
	UPROPERTY(VisibleInstanceOnly, Category=Debug, meta=(AllowPrivateAccess=true))
	TArray<FMappingContextLayer> MappingContextStack;
	
	bool CanPushInputMappingContext(const TArray<FGameplayTag>& ContextTags) const;
	
#pragma endregion
	
#pragma region Events
protected:
	virtual void OnPossess(APawn* InPawn) override;
	
	UFUNCTION(BlueprintImplementableEvent, Category="Event", meta=(DisplayName="On Camera Changed"))
	void OnCameraChanged(ACameraTrigger* OldCamera, ACameraTrigger* NewCamera);
#pragma endregion
	
#pragma region Actions
	void CallAbilityTagPressed(FGameplayTag AbilityTag);
	
	void CallAbilityTagReleased(FGameplayTag AbilityTag);
	
	/// Handles movement input.
	UFUNCTION(BlueprintCallable, Category="Call", meta=(ToolTip="Input action used for movement."))
	void CallMove(const FInputActionValue& Value);
	
	/// Handles movement input.
	UFUNCTION(BlueprintCallable, Category="Call", meta=(ToolTip="Input action used for movement is released."))
	void CallMoveReleased();
	
	void CallTargetNavigation(const FInputActionValue& Value);
	void CallTargetConfirmation();
	void CallTargetCancel();
	
	void CallEquipScroll(const FInputActionValue& Value);
	void CallEquipPrevious();
	void CallEquipNext();
	
	UFUNCTION(BlueprintCallable, Category="Call", meta=(ToolTip="Input action used for aiming down sights."))
	void CallAimStart();
	
	UFUNCTION(BlueprintCallable, Category="Call", meta=(ToolTip="Input action used for aiming down sights."))
	void CallAim(const FInputActionValue& Value);
	
	UFUNCTION(BlueprintCallable, Category="Call", meta=(ToolTip="Input action used for aiming down sights."))
	void CallAimReleased();
#pragma endregion
	
#pragma region Overrides

#pragma endregion
	
private:
	void SendEquipEvent(const FGameplayTag& DirectionTag) const;
};
