// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace BaseGameplayTags
{
#pragma region Weapon
	
#pragma region Weapon_Stat_Static
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_FirePower)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_FireRate)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_Range)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_MagazineSize)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_MaxAmmo)
#pragma endregion
	
#pragma region Weapon_Stat_Dynamic
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_MagazineAmmo)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_SpareAmmo)
#pragma endregion
#pragma endregion
	
	
#pragma region UI 
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(UI_Layer_GameAndUi)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(UI_Layer_Game)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(UI_Layer_Menu)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(UI_Layer_Modal)
#pragma endregion
#pragma region Item
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_MaxStackCount)
#pragma endregion
	
#pragma region State
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Aiming)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Dead)
#pragma endregion

#pragma region Input
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(IMC_Global)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(IMC_Character)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(IMC_NeuralPause)
	
	
	
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_CMC_Move)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_CMC_Jump)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look)
	
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Equip)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Equip_Next)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Equip_Previous)
	
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Shoot)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Reload)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_SwapFireMode)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Aim)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Equip)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Unequip)
	
#pragma region UIInput 
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_UI_Confirm)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_UI_Back)
#pragma endregion 

#pragma region NeuralInput 
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_NeuralPause_Confirm)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_NeuralPause_Cancel)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_NeuralPause_NavigateTarget)
#pragma endregion
	
#pragma endregion
	
#pragma region Gameplay Ability
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_Death)
	
#pragma region NeuralPause
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause)
	
#pragma region NeuralStep
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause_NeuralStep_SelectingTarget)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause_NeuralStep_SelectingAbility)
#pragma endregion
	
#pragma region NeuralHack 
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause_NeuralHack_Booster)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause_NeuralHack_Slower)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause_NeuralHack_Control)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause_NeuralHack_SelfDestruct)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayAbility_NeuralPause_NeuralHack_FallenMagazine)
#pragma endregion

	
#pragma endregion
#pragma region Cue 
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_NeuralPause_IsActive)
#pragma endregion 
	
	
	
#pragma endregion
	
#pragma region Status 
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_AP_Regen)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Movement_SpeedBoost)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Movement_SpeedDown)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Weapon_FallenMagazine)
#pragma endregion 
	
#pragma region Data
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Damage)
#pragma endregion
	
#pragma region Buff & Debuff
	
#pragma region Debuff
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Debuff_SpeedDown)	
#pragma endregion 
	
#pragma region Buff
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Buff_SpeedBoost)
	NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Buff_FallenMagazine)
#pragma endregion
	
#pragma endregion
	
#pragma region Cooldown
	//NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_NeuralHack_Booster)
	//NEUROMANCER_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_NeuralHack_Slower)
#pragma endregion 


}
