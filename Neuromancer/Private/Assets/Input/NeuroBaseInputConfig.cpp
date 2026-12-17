// Fill out your copyright notice in the Description page of Project Settings.


#include "Assets/Input/NeuroBaseInputConfig.h"


const UInputAction* UNeuroBaseInputConfig::FindNativeInputActionByTag(const FGameplayTag& GameplayTag) const
{
	for (const FBaseInputAction& Action : NativeInputActions)
	{
		if (Action.InputAction && Action.InputTag == GameplayTag)
		{
			return Action.InputAction;
		}
	}
	return nullptr;
}
