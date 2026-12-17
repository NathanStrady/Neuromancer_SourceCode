// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "Assets/AbilitySystem/NeuroBaseAbilitySystemComponent.h"
#include "Assets/NeuralPause/Hackable.h"
#include "GameFramework/Actor.h"
#include "BaseHackableActor.generated.h"

class UWidgetComponent;
class UNeuroBaseAbilitySystemComponent;

UCLASS()
class NEUROMANCER_API ABaseHackableActor : public AActor, public IHackable, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseHackableActor(const FObjectInitializer& ObjectInitializer);

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return NeuroAbilitySystemComponent; }
	virtual void BeginDestroy() override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Hack)
	FGameplayTagContainer SupportedHackTags;

	virtual void OnDestruct(FGameplayTag CallbackTag, int32 NewCount);

	UFUNCTION(BlueprintImplementableEvent, Category=Event, meta=(DisplayName="On Destruct"))
	void K2_OnDestruct();
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual FGameplayTagContainer GetSupportedHackTags() const override;
	virtual UNeuroTargetMarker* GetTargetMarker() override;
	virtual void SetTargetMarkerVisible(bool bVisible) override;
	
	UPROPERTY(EditDefaultsOnly, Category=Mesh)
	TObjectPtr<UStaticMeshComponent> MeshComponent;
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UWidgetComponent> TargetMarkerWidgetComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UNeuroBaseAbilitySystemComponent> NeuroAbilitySystemComponent;
	
	virtual void NativeDestruct();
};
