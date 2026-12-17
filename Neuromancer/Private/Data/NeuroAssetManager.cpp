// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/NeuroAssetManager.h"

#include "Engine/Engine.h"

void UNeuroAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();
}

UNeuroAssetManager& UNeuroAssetManager::Get()
{
	return *CastChecked<UNeuroAssetManager>(GEngine->AssetManager);
}

