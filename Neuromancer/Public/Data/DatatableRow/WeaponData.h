

#pragma once

#include "CoreMinimal.h"
#include "Data/DataAsset/WeaponPrimaryDataAsset.h"
#include "Engine/DataTable.h"
#include "GameFramework/DamageType.h"
#include "WeaponData.generated.h"

/// Data row describing a weapon configuration.
/// Used in DataTables to define weapon stats, behavior, and available fire modes.
USTRUCT(BlueprintType, meta = (ToolTip = "Data row describing a weapon configuration for DataTables."))
struct FWeaponData : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	/// Damage dealt per shot.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ToolTip="Damage dealt per shot."))
	float FirePower = 0;

	/// Damage type applied when hitting an actor.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ToolTip="Damage type applied when hitting an actor."))
	TSubclassOf<UDamageType> DamageType;

	/// Number of bullets per magazine.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ToolTip="Number of bullets per magazine."))
	int MagazineSize = 0;

	/// Maximum ammo capacity carried for this weapon.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ToolTip="Maximum ammo capacity carried for this weapon."))
	int MaxAmmo = 0;

	/// Time between shots (fire rate).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ToolTip="Time between shots (fire rate)."))
	float FireRate = 0;
	
	/// Maximum distance for hitscan weapons.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Stats", meta=(ToolTip="Maximum distance for hitscan weapons."))
	float Range = 1000.f;

	/// List of available fire mode (e.g., semi-auto, full-auto).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Mods", meta=(MustImplement="/Script/Neuromancer.FireMode", ToolTip="List of available fire mode."))
	TSet<TSubclassOf<UObject>> FireModeClasses;
};
