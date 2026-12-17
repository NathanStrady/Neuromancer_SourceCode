// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NeuroBaseGameplayTags.h"
#include "Assets/Inventory/NeuroInventoryItemInstance.h"
#include "Assets/Weapons/NeuroWeaponInstance.h"
#include "NeuroRangedWeaponInstance.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroRangedWeaponInstance : public UNeuroWeaponInstance
{
	GENERATED_BODY()
	
public:
	virtual void OnEquipped() override;
	virtual void OnUnequipped() override;
	
	UFUNCTION(BlueprintCallable)
	void UpdateFiringTime();
	
	UFUNCTION(BlueprintPure)
	float GetTimeSinceLastFiredWith() const;
		
	UFUNCTION(BlueprintPure)
	int32 GetBulletsPerCartridge() const { return BulletsPerCartridge; }
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon Equipment")
	float GetFireRate() const
	{
		UNeuroInventoryItemInstance* ItemInstance = Cast<UNeuroInventoryItemInstance>(GetInstigator());
		if (!ItemInstance)
			return 0.f;
		
		return ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_FireRate);
	}
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon Equipment")
	int32 GetFirePower() const
	{
		UNeuroInventoryItemInstance* ItemInstance = Cast<UNeuroInventoryItemInstance>(GetInstigator());
		if (!ItemInstance)
			return 0.f;
		
		return ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_FirePower);
	}
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon Equipment")
	int32 GetSpareAmmo() const
	{
		UNeuroInventoryItemInstance* ItemInstance = Cast<UNeuroInventoryItemInstance>(GetInstigator());
		if (!ItemInstance)
			return 0.f;
		
		return ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_SpareAmmo);
	}
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon Equipment")
	int32 GetMagazineAmmo() const
	{
		UNeuroInventoryItemInstance* ItemInstance = Cast<UNeuroInventoryItemInstance>(GetInstigator());
		if (!ItemInstance)
			return 0.f;
		
		return ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_MagazineAmmo);
	}
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon Equipment")
	int32 GetMagazineSize() const
	{
		UNeuroInventoryItemInstance* ItemInstance = Cast<UNeuroInventoryItemInstance>(GetInstigator());
		if (!ItemInstance)
			return 0.f;
		
		return ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_MagazineSize);
	}
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon Equipment")
	int32 GetMaxAmmo() const
	{
		UNeuroInventoryItemInstance* ItemInstance = Cast<UNeuroInventoryItemInstance>(GetInstigator());
		if (!ItemInstance)
			return 0.f;
		
		return ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_MaxAmmo);
	}
	
	UFUNCTION(BlueprintPure, Category="Ranged Weapon Equipment")
	int32 GetFireRange() const
	{
		UNeuroInventoryItemInstance* ItemInstance = Cast<UNeuroInventoryItemInstance>(GetInstigator());
		if (!ItemInstance)
			return 0.f;
		
		return ItemInstance->GetStatTagStack(BaseGameplayTags::Stat_Range);
	}

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon Config")
	int32 BulletsPerCartridge = 1;
	
private:
	double TimeLastEquipped = -1.f;
	double TimeLastFired = -1.f;
	
};
