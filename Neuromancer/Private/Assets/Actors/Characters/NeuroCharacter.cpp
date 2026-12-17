// Fill out your copyright notice in the Description page of Project Settings.

#include "Assets/Actors/Characters/NeuroCharacter.h"

#include "AbilitySystemComponent.h"
#include "NeuroBaseGameplayTags.h"
#include "Assets/AbilitySystem/NeuroPauseAbilitySystemComponent.h"
#include "Assets/AbilitySystem/Attributes/NeuroCombatSet.h"
#include "Assets/AbilitySystem/Attributes/NeuroHealthSet.h"
#include "Assets/AbilitySystem/Attributes/NeuroMovementSet.h"
#include "Assets/AbilitySystem/Attributes/NeuroNeuralPauseAttributeSet.h"
#include "Assets/Actors/Characters/AC/NeuroMovementComponent.h"
#include "Assets/Equipments/NeuroEquipmentManagerComponent.h"
#include "Assets/Inventory/NeuroInventoryManagerComponent.h"
#include "Assets/Inventory/NeuroQuickbarComponent.h"
#include "Assets/NeuralPause/NeuralPauseManagerComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"

void ANeuroCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

void ANeuroCharacter::BeginDestroy()
{
	if (NeuroAbilitySystemComponent)
	{
		NeuroAbilitySystemComponent->RegisterGameplayTagEvent(BaseGameplayTags::State_Dead).RemoveAll(this);
	}
	Super::BeginDestroy();
}

ANeuroCharacter::ANeuroCharacter(const FObjectInitializer& ObjectInitializer) :
	Super(ObjectInitializer.SetDefaultSubobjectClass<UNeuroMovementComponent>(CharacterMovementComponentName))
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	
	// TODO: Replace with a data asset
	if (UNeuroMovementComponent* NeuroCMC = Cast<UNeuroMovementComponent>(GetCharacterMovement()))
	{
		NeuroMovementComponent = NeuroCMC;
		NeuroMovementComponent->bOrientRotationToMovement = true;
		NeuroMovementComponent->RotationRate = FRotator(0.0f, 1000.0f, 0.0f);
		NeuroMovementComponent->JumpZVelocity = 500.f;
		NeuroMovementComponent->AirControl = 1.f;
		NeuroMovementComponent->MaxWalkSpeed = 500.f;
		NeuroMovementComponent->MinAnalogWalkSpeed = 20.f;
		NeuroMovementComponent->BrakingDecelerationWalking = 2000.f;
		NeuroMovementComponent->BrakingDecelerationFalling = 1500.0f;
	}
	
	NeuroEquipmentManagerComponent = CreateDefaultSubobject<UNeuroEquipmentManagerComponent>(TEXT("NeuroEquipmentManagerComponent"));
	NeuroInventoryManagerComponent = CreateDefaultSubobject<UNeuroInventoryManagerComponent>(TEXT("NeuroInventoryManagerComponent"));
	NeuroQuickbarComponent = CreateDefaultSubobject<UNeuroQuickbarComponent>(TEXT("NeuroQuickbarComponent"));
	NeuroAbilitySystemComponent = CreateDefaultSubobject<UNeuroPauseAbilitySystemComponent>("NeuroAbilitySystemComponent");
	
	NeuroNeuralPauseManagerComponent = CreateDefaultSubobject<UNeuralPauseManagerComponent>("NeuroNeuralPauseManagerComponent");
	NeuroHealthSet = CreateDefaultSubobject<UNeuroHealthSet>("HealthAttributeSet");
	NeuroPauseSet = CreateDefaultSubobject<UNeuroNeuralPauseAttributeSet>("NeuralPauseAttributeSet");
	NeuroCombatSet = CreateDefaultSubobject<UNeuroCombatSet>("CombatAttributeSet");
	NeuroMovementSet = CreateDefaultSubobject<UNeuroMovementSet>("MovementAttributeSet");
	
	TargetMarkerWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("TargetMarkerWidget"));
	TargetMarkerWidgetComponent->SetupAttachment(RootComponent);
	TargetMarkerWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	TargetMarkerWidgetComponent->SetVisibility(false);
}

void ANeuroCharacter::DoAbilityPressed(const FGameplayTag& GameplayTag) const
{
	if (!NeuroAbilitySystemComponent) return;
	NeuroAbilitySystemComponent->AbilityInputTagPressed(GameplayTag);
}

void ANeuroCharacter::DoAbilityReleased(const FGameplayTag& GameplayTag) const
{
	if (!NeuroAbilitySystemComponent) return;
	NeuroAbilitySystemComponent->AbilityInputTagReleased(GameplayTag);
}

UAbilitySystemComponent* ANeuroCharacter::GetAbilitySystemComponent() const
{
	return NeuroAbilitySystemComponent;
}

void ANeuroCharacter::DoAimStart()
{
	if (!NeuroMovementComponent)
	{
		return; 
	}
	
	NeuroMovementComponent->bOrientRotationToMovement = false;
	NeuroMovementComponent->bUseControllerDesiredRotation = true;
	bIsAiming = true;
	GetAbilitySystemComponent()->AddLooseGameplayTag(BaseGameplayTags::State_Aiming);
}

void ANeuroCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ANeuroCharacter::DoAimReleased()
{
	if (!NeuroMovementComponent)
	{
		return; 
	}
	
	NeuroMovementComponent->bOrientRotationToMovement = true;
	NeuroMovementComponent->bUseControllerDesiredRotation = false;
	bIsAiming = false;
	GetAbilitySystemComponent()->RemoveLooseGameplayTag(BaseGameplayTags::State_Aiming);
}

void ANeuroCharacter::DoMove(const FVector& WorldDirection, const float InputMagnitude)
{
	if (!GetController())
		return;
	
	AddMovementInput(WorldDirection, InputMagnitude);
}


void ANeuroCharacter::OnDeath(FGameplayTag CallbackTag, int32 NewCount)
{
	if (CallbackTag.MatchesTagExact(BaseGameplayTags::State_Dead))
	{
		NativeDeath();
		K2_OnDeath();
	}
}

FGameplayTagContainer ANeuroCharacter::GetSupportedHackTags() const
{
	return SupportedHackTags;
}

void ANeuroCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (!BaseAbilitySet)
	{
		return;
	}
	
	BaseAbilitySet->GiveToAbilitySystem(NeuroAbilitySystemComponent, nullptr, this); 
	
	if (NeuroAbilitySystemComponent)
	{
		NeuroAbilitySystemComponent->ReactiveAbilities->GiveToAbilitySystem(NeuroAbilitySystemComponent, nullptr, this);
	}
}


void ANeuroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (NeuroAbilitySystemComponent)
	{
		NeuroAbilitySystemComponent->InitAbilityActorInfo(this, this);
		NeuroAbilitySystemComponent->RegisterGameplayTagEvent(BaseGameplayTags::State_Dead).AddUObject(this, &ANeuroCharacter::OnDeath);
		NeuroMovementComponent->InitializeWithAbilitySystem(NeuroAbilitySystemComponent);
	}
}

UNeuroTargetMarker* ANeuroCharacter::GetTargetMarker()
{
	if (!TargetMarkerWidgetComponent)
	{
		return nullptr;
	}
	
	UNeuroTargetMarker* TargetMarkerWidget = Cast<UNeuroTargetMarker>(TargetMarkerWidgetComponent->GetWidget());
	if (!TargetMarkerWidget)
	{
		TargetMarkerWidgetComponent->InitWidget();
		TargetMarkerWidget = Cast<UNeuroTargetMarker>(TargetMarkerWidgetComponent->GetWidget());
	}

	return TargetMarkerWidget;
}

void ANeuroCharacter::NativeDeath()
{
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCharacterMovement()->DisableMovement();
	
	FVector Impulse = GetActorForwardVector() * -10000.f; 
	Impulse.Z = 15000;
	GetMesh()->AddImpulseAtLocation(Impulse, GetActorLocation());
}

void ANeuroCharacter::SetTargetMarkerVisible(bool bVisible)
{
	if (TargetMarkerWidgetComponent)
	{
		TargetMarkerWidgetComponent->SetVisibility(bVisible);
	}
}


