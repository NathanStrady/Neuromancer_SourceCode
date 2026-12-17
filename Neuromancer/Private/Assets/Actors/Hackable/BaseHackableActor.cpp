// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Actors/Hackable/BaseHackableActor.h"

#include "NeuroBaseGameplayTags.h"
#include "Assets/AbilitySystem/NeuroBaseAbilitySystemComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/StaticMesh.h"


ABaseHackableActor::ABaseHackableActor(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	SetRootComponent(MeshComponent);
	
	NeuroAbilitySystemComponent = CreateDefaultSubobject<UNeuroBaseAbilitySystemComponent>("NeuroAbilitySystemComponent");
	
	// Target Marker
	TargetMarkerWidgetComponent = CreateDefaultSubobject<UWidgetComponent>("TargetMarkerWidgetComponent");
	TargetMarkerWidgetComponent->SetupAttachment(MeshComponent);
	TargetMarkerWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	TargetMarkerWidgetComponent->SetVisibility(false);
	
	
}

// Called when the game starts or when spawned
void ABaseHackableActor::BeginPlay()
{
	if (NeuroAbilitySystemComponent)
	{
		NeuroAbilitySystemComponent->InitAbilityActorInfo(this, this);
		NeuroAbilitySystemComponent->RegisterGameplayTagEvent(BaseGameplayTags::State_Dead).AddUObject(this, &ABaseHackableActor::OnDestruct);
	}
	
	Super::BeginPlay();
}

void ABaseHackableActor::OnDestruct(FGameplayTag CallbackTag, int32 NewCount)
{
	if (CallbackTag.MatchesTagExact(BaseGameplayTags::State_Dead))
	{
		K2_OnDestruct();
		NativeDestruct();
	}
}

void ABaseHackableActor::BeginDestroy()
{
	if (NeuroAbilitySystemComponent)
	{
		NeuroAbilitySystemComponent->RegisterGameplayTagEvent(BaseGameplayTags::State_Dead).RemoveAll(this);
	}
	Super::BeginDestroy();
}

// Called every frame
void ABaseHackableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

FGameplayTagContainer ABaseHackableActor::GetSupportedHackTags() const
{
	return SupportedHackTags;
}

UNeuroTargetMarker* ABaseHackableActor::GetTargetMarker()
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

void ABaseHackableActor::SetTargetMarkerVisible(bool bVisible)
{
	if (TargetMarkerWidgetComponent)
	{
		TargetMarkerWidgetComponent->SetVisibility(bVisible);
	}
}

void ABaseHackableActor::NativeDestruct()
{
	Destroy();
}

