// Fill out your copyright notice in the Description page of Project Settings.


#include "NeuroBaseGameplayTags.h"
#include "NativeGameplayTags.h"

// NeuroBaseGameplayTags.cpp
#include "NeuroBaseGameplayTags.h"
#include "NativeGameplayTags.h"

namespace BaseGameplayTags
{
#pragma region Weapon_Stat_Static
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_FirePower, "Stat.FirePower", "Damage dealt per shot. Static, read-only from weapon data.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_FireRate, "Stat.FireRate", "Rate of fire of a weapon, in shots per second. Static, read-only from weapon data.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_Range, "Stat.Range", "Maximum effective distance for hitscan weapons. Static, read-only from weapon data.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_MagazineSize, "Stat.MagazineSize", "Maximum number of bullets a magazine can hold. Static, read-only from weapon data.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_MaxAmmo, "Stat.MaxAmmo", "Maximum ammo of a weapon.")
#pragma endregion

#pragma region Weapon_Stat_Dynamic
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_MagazineAmmo, "Stat.MagazineAmmo", "Current bullets remaining in the magazine. Mutable, stored on the Item Instance.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_SpareAmmo, "Stat.SpareAmmo", "Current reserve ammo carried for this weapon, excluding the magazine. Mutable, stored on the Item Instance.")
#pragma endregion

#pragma region FireMode
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(FireMode_SemiAuto, "FireMode.SemiAuto", "Fires a single shot per input activation.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(FireMode_Burst, "FireMode.Burst", "Fires a fixed number of shots per input activation.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(FireMode_FullAuto, "FireMode.FullAuto", "Fires continuously while the input is held, at the weapon's fire rate.")
#pragma endregion
	
#pragma region UI
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(UI_Layer_GameAndUi, "UI.Layer.GameAndUi", "UI Layer for game and ui.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(UI_Layer_Modal, "UI.Layer.Modal", "UI Layer for modal.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(UI_Layer_Game, "UI.Layer.Game", "UI Layer for game.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(UI_Layer_Menu, "UI.Layer.Menu", "UI Layer for menu.")
#pragma endregion
	
#pragma region Item
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_MaxStackCount, "Stat.MaxStatCount", "Max Stack Count for an stackable item.")
#pragma endregion
	
#pragma region State
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Aiming, "State.Aiming", "State tag bound to the aiming state.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Dead, "State.Dead", "State tag bound to the death state.")
#pragma endregion
	
#pragma region Input
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(IMC_Global, "IMC.Global", "IMC bound to all the input that are globals, such as activate pause menu for instance.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(IMC_Character, "IMC.Character", "IMC bound to controller and character logic such as movement, shooting, crouching...")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(IMC_NeuralPause, "IMC.NeuralPause", "IMC bound to neural pause input and logic such as confirm, cancel step or navigate.")
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_CMC_Move, "InputTag.CMC.Move", "Input tag bound to the move logic.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_CMC_Jump, "InputTag.CMC.Jump", "Input tag bound to the jump logic.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look, "InputTag.Look", "Input tag bound to the look logic.")

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Equip, "InputTag.Equip", "Input Tag bound to the global equip logic.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Equip_Next, "InputTag.Equip.Next", "Input tag bound to the equip next logic.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Equip_Previous, "InputTag.Equip.Previous", "Input tag bound to the equip previous logic.")
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Weapon_Shoot, "InputTag.Weapon.Shoot", "Input tag bound to the weapon's primary fire action.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Weapon_Reload, "InputTag.Weapon.Reload", "Input tag bound to reloading the currently equipped weapon.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Weapon_SwapFireMode, "InputTag.Weapon.SwapFireMode", "Input tag bound to cycling between available fire modes.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Weapon_Aim, "InputTag.Weapon.Aim", "Input tag bound to aiming down sights.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Weapon_Equip, "InputTag.Weapon.Equip", "Input tag bound to equipping a weapon from the inventory.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Weapon_Unequip, "InputTag.Weapon.Unequip", "Input tag bound to unequipping the currently held weapon.")
	
#pragma region UIInput 
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_UI_Confirm, "InputTag.Confirm", "Input Tag bound to the Confirmation button.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_UI_Back, "InputTag.Back", "Input Tag bound to the Back button.")
#pragma endregion 
	
#pragma region NeuralPause
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_NeuralPause_Confirm, "InputTag.NeuralPause.Confirm", "Input Tag bound to the neural pause for confirm the hacking target.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_NeuralPause_Cancel, "InputTag.NeuralPause.Cancel", "Input Tag bound to the neural pause for cancelling the current step.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_NeuralPause_NavigateTarget, "InputTag.NeuralPause.NavigateTarget", "Input Tag bound to the neural pause for navigating towards a target.")
#pragma endregion


#pragma endregion
	
#pragma region Gameplay Abilities
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_Death, "GameplayAbility.Death", "Tag for death ability.")
	
#pragma region NeuralPause
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause, "GameplayAbility.NeuralPause", "Root tag for neural pause abilities.")
	
	
#pragma region NeuralPauseState
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause_NeuralStep_SelectingTarget, "GameplayAbility.NeuralPause.NeuralStep.SelectingTarget", "Tag bound to the select target state of the neural pause.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause_NeuralStep_SelectingAbility, "GameplayAbility.NeuralPause.NeuralStep.SelectingAbility", "Tag bound to the select ability state of the neural pause.")
#pragma endregion 
	
	
#pragma region NeuralHack
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause_NeuralHack_Booster, "GameplayAbility.NeuralPause.NeuralHack.Booster", "Tag bound to the gameplay ability that boost the speed of the player.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause_NeuralHack_Slower, "GameplayAbility.NeuralPause.NeuralHack.Slower", "Tag bound to the gameplay ability that slow the speed of an enemy.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause_NeuralHack_SelfDestruct, "GameplayAbility.NeuralPause.NeuralHack.SelfDestruct", "Tag bound to the gameplay ability that force an enemy to self destruct.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause_NeuralHack_Control, "GameplayAbility.NeuralPause.NeuralHack.Control", "Tag bound to the gameplay ability that control an enemy to make it an ally controllable.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayAbility_NeuralPause_NeuralHack_FallenMagazine, "GameplayAbility.NeuralPause.NeuralHack.FallenMagazine", "Tag bound to the gameplay ability that give unlimited ammo for short a period of time.")
#pragma endregion
	
#pragma endregion
	
#pragma region NeuralGameplayCue
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_NeuralPause_IsActive, "GameplayCue.NeuralPause.IsActive", "Tag bound to the gameplay cue for the moment when the neural pause is activated.")
#pragma endregion 
	
#pragma endregion
	
#pragma region Status
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_AP_Regen, "Status.AP.Regen", "Tag bound to the status of action point regeneration.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Movement_SpeedBoost, "Status.Movement.SpeedBoost", "Tag Bound to the speed boost movement buff.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Movement_SpeedDown, "Status.Movement.SpeedDown", "Tag Bound to the speed down movement debuff.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Weapon_FallenMagazine, "Status.Weapon.FallenMagazine", "Tag Bound to the infinite ammunition weapon buff.")
#pragma endregion
	
#pragma region Buff & Debuff
	
#pragma region Debuff
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Debuff_SpeedDown, "Debuff.SpeedDown", "Tag bound to the speed down debuff.")	
#pragma endregion
	
#pragma region Buff
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Buff_SpeedBoost, "Buff.SpeedBoost", "Tag bound to the speed boost buff.")	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Buff_FallenMagazine, "Buff.FallenMagazine", "Tag bound to the fallen magazine buff.")
#pragma endregion
	
#pragma endregion
	
#pragma region Data 
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Data_Damage, "Data.Damage", "SetByCaller magnitude tag for Damage GEs.")
#pragma endregion
}
