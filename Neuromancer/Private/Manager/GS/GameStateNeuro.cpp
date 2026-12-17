// Fill out your copyright notice in the Description page of Project Settings.


#include "Manager/GS/GameStateNeuro.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "Assets/Actors/Trigger/CameraTrigger.h"
#include "Camera/CameraActor.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

ACameraTrigger* AGameStateNeuro::FindCameraByTag(FGameplayTag& Tag)
{
	FGameplayTagQuery Query = FGameplayTagQuery::MakeQuery_MatchTag(Tag);

	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACameraTrigger::StaticClass(), Found);

	for (AActor* Actor : Found)
	{
		ACameraTrigger* Trigger = Cast<ACameraTrigger>(Actor);
		if (!Trigger) continue;

		if (bool bMatches = Query.Matches(Trigger->CameraTags))
		{
			return Trigger;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("FindCameraByTag: no camera found for [%s]"), *Tag.ToString());
	return nullptr;
}
