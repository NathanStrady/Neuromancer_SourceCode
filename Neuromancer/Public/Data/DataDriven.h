// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "UObject/Interface.h"
#include "DataDriven.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType)
class UDataDriven : public UInterface
{
	GENERATED_BODY()
};


class NEUROMANCER_API IDataDriven
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="DataTable")
	bool LoadDataTableRow(const FDataTableRowHandle& RowHandle);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="DataTable")
	bool LoadDataAsset(const FPrimaryAssetId& AssetId, const TArray<FName>& Bundles);
	
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="Data")
	void OnDataAssetLoaded(UObject* LoadedAsset);
};
