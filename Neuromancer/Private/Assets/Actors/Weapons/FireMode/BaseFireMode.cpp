// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Actors/Weapons/FireMode/BaseFireMode.h"

#include "TimerManager.h"
#include "Assets/Weapons/BaseWeapon.h"


bool UBaseFireMode::Fire_Implementation(ABaseWeapon* Weapon)
{
	/*
	if (!Weapon->CanFire())
		return false;
	
	Weapon->SpawnProjectile(); 
	Weapon->GetWorldTimerManager().SetTimer(
		Weapon->FireRateTimer,
		FTimerDelegate::CreateLambda([this](){}),
		Weapon->GetFireRate(),
		false 
	);
	*/
	unimplemented();
	
	return true;
}
