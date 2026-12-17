// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BlockingCubeVolume.generated.h"

class UBoxComponent;

/// Actor combining 6 individually-scalable box collision faces (top, bottom, front, back, left, right)
/// to form a hollow blocking cube. Useful for camera-blocking volumes, room bounds, or trigger shells
/// where a single solid box would be too coarse, or where individual faces need different collision
/// responses (e.g. ignoring a custom trace channel on the ceiling but not the walls).
UCLASS()
class NEUROMANCER_API ABlockingCubeVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABlockingCubeVolume();

protected:
#pragma region Faces
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cube|Faces")
	TObjectPtr<USceneComponent> Root;
 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cube|Faces")
	TObjectPtr<UBoxComponent> TopFace;
 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cube|Faces")
	TObjectPtr<UBoxComponent> BottomFace;
 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cube|Faces")
	TObjectPtr<UBoxComponent> FrontFace;
 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cube|Faces")
	TObjectPtr<UBoxComponent> BackFace;
 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cube|Faces")
	TObjectPtr<UBoxComponent> LeftFace;
 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cube|Faces")
	TObjectPtr<UBoxComponent> RightFace;
#pragma endregion
	
#pragma region Dimensions
	/// Overall size of the cube (X = depth, Y = width, Z = height), in unreal units.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cube|Dimensions",
		meta=(ToolTip="Overall outer size of the cube shell. Updates face positions and scale in the editor."))
	FVector CubeSize = FVector(500.f, 500.f, 500.f);
 
	/// Thickness of each face wall, in unreal units.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cube|Dimensions",
		meta=(ToolTip="Thickness of each individual face. Kept small relative to CubeSize to behave like thin walls.", ClampMin="1.0"))
	float FaceThickness = 10.f;
#pragma endregion
	
#pragma region Collision
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cube|Collision",
		meta=(ToolTip="Collision profile name used by all the face of the cube."))
	FName CollisionProfileName = FName("Cursor");
#pragma endregion
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category="Cube",
	meta=(ToolTip="Rebuilds all 6 face positions and scales from the current CubeSize and FaceThickness."))
	void RebuildCube() const;
	
	virtual void OnConstruction(const FTransform& Transform) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
	/// Helper to configure a single face's relative location and box extent.
	void SetupFace(UBoxComponent* Face, const FVector& RelativeLocation, const FVector& BoxExtent) const;
	

	

};
