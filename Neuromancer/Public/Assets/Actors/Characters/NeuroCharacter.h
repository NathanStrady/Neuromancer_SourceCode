// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "Assets/NeuralPause/Hackable.h"
#include "GameFramework/Character.h"
#include "NeuroCharacter.generated.h"

class UNeuroMovementSet;
class UNeuroCombatSet;
class UNeuroHealthSet;
class UNeuroNeuralPauseAttributeSet;
class UNeuroPauseAbilitySystemComponent;
class UWidgetComponent;
class UNeuroAbilitySet;
struct FGameplayTag;
class UNeuralPauseManagerComponent;
class UNeuroQuickbarComponent;
class UNeuroEquipmentManagerComponent;
class UNeuroBaseAbilitySystemComponent;
class UNeuroInventoryManagerComponent;
class UNeuroWeaponComponent;
class UNeuroMovementComponent;
class UNeuroTargetMarker;

UCLASS()
class NEUROMANCER_API ANeuroCharacter : public ACharacter , public IAbilitySystemInterface, public IHackable
{
	GENERATED_BODY()

public:
	
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginDestroy() override;
#pragma region Refs 
	/// Custom movement component.
	UPROPERTY(Category=Character, BlueprintReadOnly, VisibleAnywhere, meta=(ToolTip="Custom movement component.", AllowPrivateAccess=true))
	TObjectPtr<UNeuroMovementComponent> NeuroMovementComponent;
	
	UPROPERTY(Category=Character, BlueprintReadOnly, VisibleAnywhere, meta=(ToolTip="Custom Inventory manager component.", AllowPrivateAccess=true))
	TObjectPtr<UNeuroInventoryManagerComponent> NeuroInventoryManagerComponent;
	
	UPROPERTY(Category=Character, BlueprintReadOnly, VisibleAnywhere, meta=(ToolTip="Ability System Component.", AllowPrivateAccess=true))
	TObjectPtr<UNeuroPauseAbilitySystemComponent> NeuroAbilitySystemComponent;
	
	UPROPERTY(Category=Character, BlueprintReadOnly, VisibleAnywhere, meta=(ToolTip="Ability System Component.", AllowPrivateAccess=true))
	TObjectPtr<UNeuroEquipmentManagerComponent> NeuroEquipmentManagerComponent;
	
	UPROPERTY(Category=Character, BlueprintReadOnly, VisibleAnywhere, meta=(ToolTip="QuickBar Component.", AllowPrivateAccess=true))
	TObjectPtr<UNeuroQuickbarComponent> NeuroQuickbarComponent;
	
	UPROPERTY(Category=Character, BlueprintReadOnly, VisibleAnywhere, meta=(ToolTip="QuickBar Component.", AllowPrivateAccess=true))
	TObjectPtr<UNeuralPauseManagerComponent> NeuroNeuralPauseManagerComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Neural Pause")
	TObjectPtr<UWidgetComponent> TargetMarkerWidgetComponent;
#pragma endregion
	
	
#pragma region Constructors/Destructors
	// Sets default values for this character's properties
	ANeuroCharacter(const FObjectInitializer& ObjectInitializer);
#pragma endregion

#pragma region Getters
	virtual class UAbilitySystemComponent* GetAbilitySystemComponent() const override;
#pragma endregion
	
#pragma region Actions 
	void DoAbilityPressed(const FGameplayTag& GameplayTag) const;
	
	void DoAbilityReleased(const FGameplayTag& GameplayTag) const;
	
	UFUNCTION(BlueprintCallable, Category="Input", meta=(ToolTip="Start Aiming."))
	void DoAimStart();
	
	/// Applies aiming input (yaw/pitch).
	UFUNCTION(BlueprintCallable, Category="Input", meta=(ToolTip="Applies aiming input (yaw and pitch)."))
	void DoAim(const float Yaw, const float Pitch);
	
	/// Stop Aiming.
	UFUNCTION(BlueprintCallable, Category="Input", meta=(ToolTip="Stop aiming."))
	void DoAimReleased();
	
	/// Applies movement input (right/forward).
	UFUNCTION(BlueprintCallable, Category="Input", meta=(ToolTip="Applies movement input (right and forward)."))
	virtual void DoMove(const FVector& WorldDirection, const float InputMagnitude);
#pragma endregion

#pragma region Anims 
	// TODO : Rework it with maybe gameplay tags
	UPROPERTY(BlueprintReadOnly)
	bool bIsAiming = false;
#pragma endregion
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Hack)
	FGameplayTagContainer SupportedHackTags;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Ability)
	TObjectPtr<const UNeuroAbilitySet> BaseAbilitySet;
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Ability)
	TObjectPtr<UNeuroHealthSet> NeuroHealthSet;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Ability)
	TObjectPtr<UNeuroCombatSet> NeuroCombatSet;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Ability)
	TObjectPtr<UNeuroNeuralPauseAttributeSet> NeuroPauseSet;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Ability)
	TObjectPtr<UNeuroMovementSet> NeuroMovementSet;
	
	virtual void OnDeath(FGameplayTag CallbackTag, int32 NewCount);
	
	UFUNCTION(BlueprintImplementableEvent, Category=Event, meta=(DisplayName="On Death"))
	void K2_OnDeath();
	
public:
	virtual FGameplayTagContainer GetSupportedHackTags() const override;
	virtual void SetTargetMarkerVisible(bool bVisible) override;
	
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual UNeuroTargetMarker* GetTargetMarker() override;

private:
	virtual void NativeDeath();
};
