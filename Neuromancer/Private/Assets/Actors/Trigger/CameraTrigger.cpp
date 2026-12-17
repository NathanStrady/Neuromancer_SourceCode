// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Actors/Trigger/CameraTrigger.h"

#include "CineCameraActor.h"
#include "CineCameraComponent.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"
#include "Assets/Physics/NeuroCollisionChannel.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "Manager/GM/GameModeMaster.h"
#include "Manager/GM/GameModeNeuro.h"

ACameraTrigger::ACameraTrigger()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	
	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);
	TriggerBox->SetWorldScale3D(FVector::OneVector);
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(RootComponent);
	CameraComponent->SetUsingAbsoluteScale(true);
}


bool ACameraTrigger::AssignCamera(AActor* OtherActor)
{
	ANeuroCharacter* NeuroCharacter = Cast<ANeuroCharacter>(OtherActor);
	if (!NeuroCharacter) return false;
	
	AGameModeNeuro* GM = Cast<AGameModeNeuro>(GetWorld()->GetAuthGameMode());
	if (!GM) return false;
	
	GM->SetPlayerCamera(NeuroCharacter, this, 0.f, VTBlend_Cubic);
	CameraComponent->SetConstraintAspectRatio(false);
	return true;
}


bool ACameraTrigger::FindTargetableActorsInSight(TArray<TScriptInterface<IHackable>>& OutHackable) const
{
	OutHackable.Reset();
	
	const FVector SightOrigin = CameraComponent->GetComponentLocation();
	const FVector SightForward = CameraComponent->GetForwardVector();
	const float CosHalfAngle = FMath::Cos(FMath::DegreesToRadians(SightHalfAngleDegrees));
	
	TArray<FOverlapResult> Overlaps;
	FCollisionShape SphereShape = FCollisionShape::MakeSphere(SightRadius);
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(NEURO_OBJECT_CHANNEL_HACKABLE);
	

	GetWorld()->OverlapMultiByObjectType(
		Overlaps,
		SightOrigin,
		FQuat::Identity,
		ObjectParams,
		SphereShape
	);

	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(CameraSightTrace), false, this);
	for (const FOverlapResult& OverlapResult : Overlaps)
	{
		AActor* Candidate = OverlapResult.GetActor();
		if (!Candidate)
			continue;
		
		
		if (!Candidate->Implements<UHackable>())
			continue;
		
		const FVector TargetLocation = Candidate->GetActorLocation();
		const FVector ToTarget = TargetLocation - SightOrigin;
		const FVector DirectionToTarget = ToTarget.GetSafeNormal();
		if (const float Dot = FVector::DotProduct(SightForward, DirectionToTarget); Dot < CosHalfAngle)
			continue;
		
		FHitResult Hit;
		bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, 
			SightOrigin,
			TargetLocation,
	ECC_Visibility,
				TraceParams
		);
		
		if (bHit && Hit.GetActor() != Candidate)
			continue;
		
		OutHackable.Add(TScriptInterface<IHackable>(Candidate));
	}
	
	if (OutHackable.Num() == 0)
		return false;
	
	return true;
}

void ACameraTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
#if WITH_EDITOR && ENABLE_DRAW_DEBUG
	if (bDrawSightDebug && IsValid(CameraComponent) && GetWorld() && !GetWorld()->IsGameWorld())
	{
		DrawSightDebugVisualization();
	}
#endif
	
	
}

#if WITH_EDITOR
bool ACameraTrigger::ShouldTickIfViewportsOnly() const
{
	return true;
}
#endif

#if WITH_EDITOR && ENABLE_DRAW_DEBUG
void ACameraTrigger::DrawSightDebugVisualization() const
{
	const FVector Origin = CameraComponent->GetComponentLocation();
	const FVector Direction = CameraComponent->GetForwardVector();
	const float HalfAngleRad = FMath::DegreesToRadians(SightHalfAngleDegrees);

	DrawDebugCone(
		GetWorld(),
		Origin,
		Direction,
		SightRadius,
		HalfAngleRad,
		HalfAngleRad,
		24,                 
		SightDebugColor,
		false,             
		-1.f               
	);
}
#endif


