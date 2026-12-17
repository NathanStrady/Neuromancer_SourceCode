// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Actors/Volumes/BlockingCubeVolume.h"

#include "Components/BoxComponent.h"

// Sets default values
ABlockingCubeVolume::ABlockingCubeVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	auto MakeFace = [this](const FName& Name) -> UBoxComponent*
	{
		UBoxComponent* Face = CreateDefaultSubobject<UBoxComponent>(Name);
		Face->SetupAttachment(Root);
		Face->SetCollisionProfileName(CollisionProfileName, false);
		Face->SetGenerateOverlapEvents(false);
		return Face;
	};
	
	TopFace = MakeFace(TEXT("TopFace"));
	BottomFace = MakeFace(TEXT("BottomFace"));
	FrontFace = MakeFace(TEXT("FrontFace"));
	BackFace = MakeFace(TEXT("BackFace"));
	LeftFace = MakeFace(TEXT("LeftFace"));
	RightFace = MakeFace(TEXT("RightFace"));
}


void ABlockingCubeVolume::RebuildCube() const
{
	const float MaxThickness = FMath::Min3(CubeSize.X, CubeSize.Y, CubeSize.Z) * 0.5f;
	const float Thickness = FMath::Clamp(FaceThickness, 1.f, FMath::Max(1.f, MaxThickness));
 
	const float HalfX = CubeSize.X * 0.5f;
	const float HalfY = CubeSize.Y * 0.5f;
	const float HalfZ = CubeSize.Z * 0.5f;
	const float HalfThickness = Thickness * 0.5f;
	
	SetupFace(TopFace, FVector(0.f, 0.f, HalfZ - HalfThickness), 
		FVector(HalfX, HalfY, HalfThickness));
	SetupFace(BottomFace, FVector(0.f, 0.f, -HalfZ + HalfThickness), 
		FVector(HalfX, HalfY, HalfThickness));
	
	SetupFace(FrontFace, FVector(HalfX - HalfThickness, 0.f, 0.f),  
		FVector(HalfThickness, HalfY, HalfZ));
	SetupFace(BackFace,  FVector(-HalfX + HalfThickness, 0.f, 0.f), 
		FVector(HalfThickness, HalfY, HalfZ));
	
	SetupFace(LeftFace,  FVector(0.f, -HalfY + HalfThickness, 0.f), 
		FVector(HalfX, HalfThickness, HalfZ));
	SetupFace(RightFace, FVector(0.f, HalfY - HalfThickness, 0.f),  
		FVector(HalfX, HalfThickness, HalfZ));
}

void ABlockingCubeVolume::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	RebuildCube();
}

#if WITH_EDITOR
void ABlockingCubeVolume::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	RebuildCube();
}
#endif

void ABlockingCubeVolume::SetupFace(UBoxComponent* Face, const FVector& RelativeLocation, const FVector& BoxExtent) const
{
	if (!Face) return;
 
	Face->SetRelativeLocation(RelativeLocation);
	Face->SetBoxExtent(BoxExtent);
}



