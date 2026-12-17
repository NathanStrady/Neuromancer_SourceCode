// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Equipments/NeuroGameplayAbility_EquipSlot.h"
#include "NeuroBaseGameplayTags.h"
#include "Assets/Actors/Characters/NeuroCharacter.h"

UNeuroGameplayAbility_EquipSlot::UNeuroGameplayAbility_EquipSlot()
{
	FAbilityTriggerData NextTrigger; 
	NextTrigger.TriggerTag = BaseGameplayTags::InputTag_Equip_Next;
	NextTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(NextTrigger);
	
	FAbilityTriggerData PrevTrigger; 
	PrevTrigger.TriggerTag = BaseGameplayTags::InputTag_Equip_Previous;
	PrevTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(PrevTrigger);
}

void UNeuroGameplayAbility_EquipSlot::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!TriggerEventData)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	ANeuroCharacter* AvatarActor = Cast<ANeuroCharacter>(GetAvatarActorFromActorInfo());
	if (!AvatarActor)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	UNeuroQuickbarComponent* Quickbar = AvatarActor->NeuroQuickbarComponent;
	if (TriggerEventData->EventTag == BaseGameplayTags::InputTag_Equip_Next)
	{
		Quickbar->EquipItemNextSlot();
	}
	
	if (TriggerEventData->EventTag == BaseGameplayTags::InputTag_Equip_Previous)
	{
		Quickbar->EquipItemPrevSlot();
	}
	
	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}
