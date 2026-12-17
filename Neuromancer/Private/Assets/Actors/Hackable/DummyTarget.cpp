// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Actors/Hackable/DummyTarget.h"

#include "Assets/AbilitySystem/Attributes/NeuroHealthSet.h"


ADummyTarget::ADummyTarget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	
	NeuroHealthSet = CreateDefaultSubobject<UNeuroHealthSet>("HealthAttributeSet");
}

void ADummyTarget::BeginPlay()
{
	Super::BeginPlay();
	const UNeuroHealthSet* HealthSet = GetAbilitySystemComponent()->GetSet<UNeuroHealthSet>();

	UE_LOG(LogTemp, Warning, TEXT("Property : %p"), &NeuroHealthSet);
	UE_LOG(LogTemp, Warning, TEXT("ASC      : %p"), HealthSet);
}







