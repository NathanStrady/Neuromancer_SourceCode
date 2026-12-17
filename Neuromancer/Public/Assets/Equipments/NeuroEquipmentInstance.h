// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "UObject/Object.h"
#include "NeuroEquipmentInstance.generated.h"

class UAbilitySystemComponent;
struct FNeuroEquipmentActorToSpawn;
class UAnimInstance;


/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, Abstract)
class NEUROMANCER_API UNeuroEquipmentInstance : public UObject
{
	GENERATED_BODY()
	
public:
#pragma region Getters
	UFUNCTION(BlueprintPure, Category=Equipment)
	TArray<AActor*> GetSpawnedActors() const { return SpawnedActors; }
	
	UFUNCTION(BlueprintCallable, Category=Equipment, meta=(DeterminesOutputType="ActorClass"))
	AActor* FindSpawnedActorByClass(TSubclassOf<AActor> ActorClass) const;
	
	UFUNCTION(BlueprintPure, Category=Equipment)
	APawn* GetPawn() const { return Cast<APawn>(GetOuter()); }
	
	UFUNCTION(BlueprintPure, Category=Equipment, meta=(DeterminesOutputType=PawnType))
	APawn* GetTypedPawn(TSubclassOf<APawn> PawnType) const;
	
	UFUNCTION(BlueprintPure, Category=Equipment)
	UObject* GetInstigator() const { return Instigator; }
	
	template <typename T>
	T* GetInstigator() const {return Cast<T>(Instigator); }
	
	UFUNCTION(BlueprintPure, Category=Equipment)
	UAbilitySystemComponent* GetOwnedASC() const;
#pragma endregion
	
#pragma region Setters
	UFUNCTION(BlueprintCallable, Category=Equipment)
	void SetInstigator(UObject* InInstigator);
#pragma endregion
	
	virtual void SpawnEquipmentActors(const TArray<FNeuroEquipmentActorToSpawn>& ActorsToSpawn);
	virtual void DestroyEquipmentActors();
	
	virtual void OnEquipped();
	virtual void OnUnequipped();
	virtual void OnInstigatorUpdated();
	
	UFUNCTION(BlueprintImplementableEvent, Category=Equipment, meta=(DisplayName="OnEquipped"))
	void K2_OnEquipped();
	
	UFUNCTION(BlueprintImplementableEvent, Category=Equipment, meta=(DisplayName="OnUnequipped"))
	void K2_OnUnequipped();

	UFUNCTION(BlueprintImplementableEvent, Category=Equipment, meta=(DisplayName="On Instigator Updated"))
	void K2_OnInstigatorUpdated();
private:
	UPROPERTY()
	TObjectPtr<UObject> Instigator;
	
	TArray<TObjectPtr<AActor>> SpawnedActors;
	
};



