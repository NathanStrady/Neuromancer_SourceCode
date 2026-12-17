// Fill out your copyright notice in the Description page of Project Settings.


#include "Manager/PC/NeuroPlayerController.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputSubsystems.h"
#include "NeuroBaseGameplayTags.h"
#include "Assets/AbilitySystem/NeuroBaseAbilitySystemComponent.h"
#include "Assets/Input/NeuroBaseInputComponent.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Assets/StateMachines/NeuroBaseStateMachine.h"
#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Manager/PCM/CameraManagerMaster.h"
#include "Manager/PS/PlayerStateNeuro.h"

ANeuroPlayerController::ANeuroPlayerController()
{
	PlayerCameraManagerClass = ACameraManagerMaster::StaticClass();
	InputComponent = CreateDefaultSubobject<UNeuroBaseInputComponent>(TEXT("InputComponent"));
}


FVector ANeuroPlayerController::GetWorldDirectionFromCameraInput(UCameraComponent* Camera, const FVector2D& InputVector) const
{
	if (InputVector.IsNearlyZero())
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerController: Movement input is zero"));
		return FVector::ZeroVector;
	}
    
	const FVector CamForward = Camera->GetForwardVector();
	const FVector CamRight = Camera->GetRightVector();
	FVector WorldDirection = (CamForward * InputVector.Y) + (CamRight * InputVector.X);
	WorldDirection.Z = 0.f;
	
	return WorldDirection.GetSafeNormal2D();
}

bool ANeuroPlayerController::CanLockMovementDirection() const
{
	if (!PS->GetPreviousCamera())
		return false;

	if (CurrentMoveInput2D.Length() < InputLockThreshold)
		return false;
	
	return true;
}

void ANeuroPlayerController::SetMovementDirectionLock(bool bInMoveDirectionLock)
{
	if (bInMoveDirectionLock)
	{
		bMovementDirectionLock = true;
		InitialMovementInputDirection = CurrentMoveInput2D.GetSafeNormal();
		LockedMoveWorldDirection = GetWorldDirectionFromCameraInput(PS->GetPreviousCamera()->CameraComponent, CurrentMoveInput2D);
	}
	else
	{
		bMovementDirectionLock = false;
	}
}

void ANeuroPlayerController::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent)
	
	UNeuroBaseInputComponent* IC = Cast<UNeuroBaseInputComponent>(PlayerInputComponent);
	if (IC)
	{
		// Abilities
		IC->BindAbilityActions(InputData, this, &ANeuroPlayerController::CallAbilityTagPressed, &ANeuroPlayerController::CallAbilityTagReleased);
		
		// Neural Pause
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_NeuralPause_Cancel, ETriggerEvent::Started, this, &ANeuroPlayerController::CallTargetCancel);
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_NeuralPause_Confirm, ETriggerEvent::Started, this, &ANeuroPlayerController::CallTargetConfirmation);
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_NeuralPause_NavigateTarget, ETriggerEvent::Started, this, &ANeuroPlayerController::CallTargetNavigation);
		
		// Move Actions
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_CMC_Move, ETriggerEvent::Triggered, this, &ANeuroPlayerController::CallMove); 
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_CMC_Move, ETriggerEvent::Completed, this, &ANeuroPlayerController::CallMoveReleased); 
		
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_Weapon_Aim, ETriggerEvent::Started, this, &ANeuroPlayerController::CallAimStart);
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ANeuroPlayerController::CallAim);
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_Weapon_Aim, ETriggerEvent::Completed, this, &ANeuroPlayerController::CallAimReleased);
		
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_Equip, ETriggerEvent::Started, this, &ANeuroPlayerController::CallEquipScroll);
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_Equip_Next, ETriggerEvent::Started, this, &ANeuroPlayerController::CallEquipNext);
		IC->BindNativeAction(InputData, BaseGameplayTags::InputTag_Equip_Previous, ETriggerEvent::Started, this, &ANeuroPlayerController::CallEquipPrevious);
	}
}

APlayerStateMaster* ANeuroPlayerController::GetPlayerStateMaster() const
{
	return CastChecked<APlayerStateMaster>(PlayerState, ECastCheckedType::NullAllowed);
}

UNeuroBaseAbilitySystemComponent* ANeuroPlayerController::GetBaseAbilitySystemComponent() const
{
	APlayerStateMaster* PlayerStateNeuro = GetPlayerStateMaster();
	return PS ? PS->GetBaseAbilitySystemComponent() : nullptr;
}

void ANeuroPlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
	if (UNeuroBaseAbilitySystemComponent* ASC = GetBaseAbilitySystemComponent())
	{
		ASC->ProcessAbilityInput(DeltaTime, bGamePaused);
	}
	Super::PostProcessInput(DeltaTime, bGamePaused);
}


void ANeuroPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerStateNeuro* NPS = GetPlayerState<APlayerStateNeuro>();
	if (!NPS)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerController: no player state found"));
		return;
	}
	NPS->OnCameraChangedDelegate.AddDynamic(this, &ANeuroPlayerController::OnCameraChanged);
	PS = NPS;
}

void ANeuroPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	if (!IsLocalPlayerController())
		return;
	
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!Subsystem)
		return;
	
	if (UInputMappingContext* GlobalContext = FindInputMappingContext(GlobalMappingContextTag))
	{
		Subsystem->AddMappingContext(GlobalContext, GlobalMappingContextPriority);
	}
	
	PushInputMappingContextLayer({ BaseGameplayTags::IMC_Character }, false);
	InitializePlayerInput(InputComponent);
}

void ANeuroPlayerController::AddMappingContext(FGameplayTag GameplayTag, UInputMappingContext* Context)
{
	if (MappingContextMap.Contains(GameplayTag))
		return;
	
	MappingContextMap.Add(GameplayTag, Context);
}

void ANeuroPlayerController::RemoveMappingContext(FGameplayTag GameplayTag)
{
	MappingContextMap.Remove(GameplayTag);
}

bool ANeuroPlayerController::CanPushInputMappingContext(const TArray<FGameplayTag>& ContextTags) const
{
	if (ContextTags.Num() > MaxContextsPerLayer)
	{
		UE_LOG(LogPlayerController, Error, TEXT("CanPushInputMappingContext: %d Max Context reached, overflow the limit of %d per layer — push cancelled"),
			ContextTags.Num(), MaxContextsPerLayer);
		return false;
	}
	
	const float BasePriority = static_cast<float>(MappingContextStack.Num() + 1) * LayerPriorityStep;
	if (const float HighestPriorityInLayer = BasePriority + static_cast<float>(ContextTags.Num() - 1); HighestPriorityInLayer >= GlobalMappingContextPriority)
	{
		UE_LOG(LogPlayerController, Error, TEXT("CanPushInputMappingContext: Calculate priority (%.1f) overflow the global one (%.1f) — push cancelled"),
			HighestPriorityInLayer, GlobalMappingContextPriority);
		return false;
	}
	
	return true;
}

void ANeuroPlayerController::PushInputMappingContextLayer(const FMappingContextLayer& NewLayer)
{
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!Subsystem)
		return;
	
	if (!CanPushInputMappingContext(NewLayer.ContextTags))
	{
		return;
	}
	
	if (NewLayer.bBlocksLowerLayers)
	{
		for (const FMappingContextLayer& Layer : MappingContextStack)
		{
			for (const FGameplayTag& Tag : Layer.ContextTags)
			{
				if (UInputMappingContext* Ctx = FindInputMappingContext(Tag))
					Subsystem->RemoveMappingContext(Ctx);
			}
		}
	}
	
	MappingContextStack.Push(NewLayer);
	const float BasePriority = static_cast<float>(MappingContextStack.Num()) * LayerPriorityStep;
	for (int32 i = 0; i < NewLayer.ContextTags.Num(); ++i)
	{
		if (UInputMappingContext* Ctx = FindInputMappingContext(NewLayer.ContextTags[i]))
			Subsystem->AddMappingContext(Ctx, BasePriority + i);
	}
}

void ANeuroPlayerController::PushInputMappingContextLayer(const TArray<FGameplayTag>& ContextTags,
                                                          const bool bBlocksLowerLayers)
{
	FMappingContextLayer NewLayer;
	NewLayer.ContextTags = ContextTags;
	NewLayer.bBlocksLowerLayers = bBlocksLowerLayers;
	PushInputMappingContextLayer(NewLayer);
}

void ANeuroPlayerController::PopInputMappingContextLayer()
{
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!Subsystem)
		return;
	
	if (MappingContextStack.Num() == 0)
	{
		UE_LOG(LogPlayerController, Warning, TEXT("PopInputMappingContextLayer: stack already empty."));
		return;
	}
	
	// Pop the current layer 
	const FMappingContextLayer PoppedLayer = MappingContextStack.Pop();
	for (const FGameplayTag& Tag : PoppedLayer.ContextTags)
	{
		if (UInputMappingContext* Ctx = FindInputMappingContext(Tag))
			Subsystem->RemoveMappingContext(Ctx);
	}
	
	if (!PoppedLayer.bBlocksLowerLayers)
		return;
	
	// Find the closest blocking layer and restore all the other one from it
	int32 RestoreFromIdx = 0;
	for (int32 i = MappingContextStack.Num() - 1; i >= 0; --i)
	{
		if (MappingContextStack[i].bBlocksLowerLayers)
		{
			RestoreFromIdx = i;
			break;
		}
	}
	
	// Restore the blocking layers.
	for (int32 LayerIdx = RestoreFromIdx; LayerIdx < MappingContextStack.Num(); ++LayerIdx)
	{
		const float BasePriority = static_cast<float>(LayerIdx + 1) * LayerPriorityStep;
		const TArray<FGameplayTag>& ContextTags = MappingContextStack[LayerIdx].ContextTags;
		for (int32 i = 0; i < ContextTags.Num(); ++i)
		{
			if (UInputMappingContext* Ctx = FindInputMappingContext(ContextTags[i]))
				Subsystem->AddMappingContext(Ctx, BasePriority + i);
		}
	}
}



UInputMappingContext* ANeuroPlayerController::FindInputMappingContext(const FGameplayTag& InputMappingContextTag) const
{
	if (const TObjectPtr<UInputMappingContext>* Found = MappingContextMap.Find(InputMappingContextTag))
	{
		return *Found;
	}
	
	UE_LOG(LogPlayerController, Warning, TEXT("FindInputMappingContext: no IMC registered for tag %s"), *InputMappingContextTag.ToString());
	return nullptr;
}

void ANeuroPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	PossessedPawn = Cast<ANeuroCharacter>(InPawn);
}

void ANeuroPlayerController::CallAbilityTagPressed(const FGameplayTag AbilityTag) 
{
	if (!PossessedPawn) return;
	PossessedPawn->DoAbilityPressed(AbilityTag);
}

void ANeuroPlayerController::CallAbilityTagReleased(const FGameplayTag AbilityTag) 
{
	if (!PossessedPawn) return;
	PossessedPawn->DoAbilityReleased(AbilityTag);
}

void ANeuroPlayerController::CallMove(const FInputActionValue& Value)
{
	if (!PossessedPawn) return; 
	CurrentMoveInput2D = Value.Get<FVector2D>();
	
	if (bMovementDirectionLock)
	{
		const float DotProduct = FVector2D::DotProduct(CurrentMoveInput2D.GetSafeNormal(), InitialMovementInputDirection);
		const float CosAngle = FMath::Cos(FMath::DegreesToRadians(StickAngleToleranceDeg));

		if (const bool bDirectionChanged = DotProduct < CosAngle)
		{
			SetMovementDirectionLock(false);
		}
		else
		{
			PossessedPawn->DoMove(LockedMoveWorldDirection, CurrentMoveInput2D.Length());
		}
	}
	else
	{
		PossessedPawn->DoMove(GetWorldDirectionFromCameraInput(PS->GetActiveCamera()->CameraComponent, CurrentMoveInput2D), CurrentMoveInput2D.Length());
	}
}

void ANeuroPlayerController::CallMoveReleased()
{
	if (bMovementDirectionLock)
		bMovementDirectionLock = false;
	
	CurrentMoveInput2D = FVector2D::ZeroVector;
}

void ANeuroPlayerController::CallTargetNavigation(const FInputActionValue& Value) 
{
	const float NavigationValue = Value.Get<float>();
	if (!PossessedPawn->NeuroNeuralPauseManagerComponent) return;
	PossessedPawn->NeuroNeuralPauseManagerComponent->DoNeuralPauseNavigation(NavigationValue);
}

void ANeuroPlayerController::CallTargetConfirmation() 
{
	if (!PossessedPawn && PossessedPawn->NeuroNeuralPauseManagerComponent) return;
	PossessedPawn->NeuroNeuralPauseManagerComponent->DoNeuralPauseConfirm();
}

void ANeuroPlayerController::CallTargetCancel() 
{
	if (!PossessedPawn && PossessedPawn->NeuroNeuralPauseManagerComponent) return;
	PossessedPawn->NeuroNeuralPauseManagerComponent->DoNeuralPauseCancel();
}

void ANeuroPlayerController::CallEquipScroll(const FInputActionValue& Value)
{
	const float ScrollValue = Value.Get<float>();
	if (ScrollValue == 0.f)
		return;
	
	SendEquipEvent(ScrollValue > 0.f ? BaseGameplayTags::InputTag_Equip_Next : BaseGameplayTags::InputTag_Equip_Previous);
}

void ANeuroPlayerController::CallEquipPrevious()
{
	SendEquipEvent(BaseGameplayTags::InputTag_Equip_Previous);
}

void ANeuroPlayerController::CallEquipNext()
{
	SendEquipEvent(BaseGameplayTags::InputTag_Equip_Next);
}


void ANeuroPlayerController::CallAimStart()
{
	if (!PossessedPawn) return; 
	PossessedPawn->DoAimStart();
}

void ANeuroPlayerController::CallAim(const FInputActionValue& Value)
{
	if (!PossessedPawn) return; 
	CurrentLookInput2D = Value.Get<FVector2D>();
	PossessedPawn->DoAim(CurrentLookInput2D.X, CurrentLookInput2D.Y);
}

void ANeuroPlayerController::CallAimReleased()
{
	if (!PossessedPawn)
		return;
	
	PossessedPawn->DoAimReleased();
}


void ANeuroPlayerController::SendEquipEvent(const FGameplayTag& DirectionTag) const
{
	if (!PossessedPawn) return;

	FGameplayEventData EventData;
	EventData.EventTag = DirectionTag;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(PossessedPawn, DirectionTag, EventData);
}

