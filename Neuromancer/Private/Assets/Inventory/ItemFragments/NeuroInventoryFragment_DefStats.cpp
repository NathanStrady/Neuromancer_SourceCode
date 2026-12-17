// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Inventory/ItemFragments/NeuroInventoryFragment_DefStats.h"
#include "NeuroBaseGameplayTags.h"
#include "Data/DatatableRow/WeaponData.h"


UNeuroInventoryFragment_DefStats::UNeuroInventoryFragment_DefStats(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

const FWeaponData* UNeuroInventoryFragment_DefStats::GetStats() const
{
	if (!StatsRow.DataTable)
	{
		return nullptr;
	}
	
	return StatsRow.GetRow<FWeaponData>(TEXT("UNeuroInventoryFragment_DefStats::GetStats"));
}

void UNeuroInventoryFragment_DefStats::OnInstanceCreated(UNeuroInventoryItemInstance* Instance)
{
	if (!Instance)
		return;
	
	const FWeaponData* Stats = GetStats();
	if (!Stats)
	{
		return;
	}

	FGameplayTag GameplayTag = BaseGameplayTags::Stat_FirePower;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, Stats->FirePower);

	GameplayTag = BaseGameplayTags::Stat_FireRate;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, Stats->FireRate);

	GameplayTag = BaseGameplayTags::Stat_Range;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, Stats->Range);

	GameplayTag = BaseGameplayTags::Stat_MagazineSize;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, Stats->MagazineSize);

	GameplayTag = BaseGameplayTags::Stat_MaxAmmo;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, Stats->MaxAmmo);

	GameplayTag = BaseGameplayTags::Stat_MagazineAmmo;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, Stats->MagazineSize);

	GameplayTag = BaseGameplayTags::Stat_SpareAmmo;
	if (GameplayTag.IsValid())
		Instance->AddStatTag(GameplayTag, Stats->MaxAmmo - Stats->MagazineSize);
	
}
