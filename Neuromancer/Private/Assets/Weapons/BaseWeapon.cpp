// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Weapons/BaseWeapon.h"

#include "Components/SkeletalMeshComponent.h"
#include "Data/DataAsset/WeaponPrimaryDataAsset.h"


ABaseWeapon::ABaseWeapon()
{
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>("GunMesh");
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetGenerateOverlapEvents(false);
	Mesh->SetCanEverAffectNavigation(false);
}

void ABaseWeapon::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if (WeaponDataAsset)
	{
		Mesh->SetSkeletalMesh(WeaponDataAsset->SkeletalMesh);
		MuzzleSocketName = WeaponDataAsset->MuzzleSocketName;
	}
}
