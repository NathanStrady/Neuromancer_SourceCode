// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Actors/Interactable/Pickup/WeaponPickup.h"
#include "Components/SkeletalMeshComponent.h"
#include "Data/NeuroAssetManager.h"

// Sets default values
AWeaponPickup::AWeaponPickup()
{
	PrimaryActorTick.bCanEverTick = false;
	
	// Mesh Init
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}



