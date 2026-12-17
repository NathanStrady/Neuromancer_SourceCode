// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"


class UWeaponPrimaryDataAsset;

UCLASS(BlueprintType, Abstract)
class NEUROMANCER_API ABaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseWeapon();
	
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintPure, Category="Mesh")
	USkeletalMeshComponent* GetMesh() const
	{
		return Mesh;
	}

	UFUNCTION(BlueprintCallable, Category="Mesh")
	void SetMesh(USkeletalMeshComponent* InMesh)
	{
		Mesh = InMesh;
	}
	
	UFUNCTION(BlueprintPure, Category="Mesh")
	FName GetMuzzleSocketName() const
	{
		return MuzzleSocketName;
	}
	
	

protected:
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TObjectPtr<UWeaponPrimaryDataAsset> WeaponDataAsset;
	
	/// Skeletal mesh representing the weapon model.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Mesh")
	TObjectPtr<USkeletalMeshComponent> Mesh;
	
	/// Socket name used to spawn projectiles or trace hits.
	UPROPERTY(BlueprintReadWrite, Category="Mesh")
	FName MuzzleSocketName;
};
