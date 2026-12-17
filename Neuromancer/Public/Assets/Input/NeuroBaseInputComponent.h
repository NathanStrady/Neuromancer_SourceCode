// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "NeuroBaseInputConfig.h"
#include "NeuroBaseInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class NEUROMANCER_API UNeuroBaseInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
public:
	template<class UserClass, typename FuncType>
	void BindNativeAction(UNeuroBaseInputConfig* InputConfig, 
		const FGameplayTag& InputTag,
		ETriggerEvent TriggerEvent, 
		UserClass* Object,
		FuncType Func);
	
	template<class UserClass, typename PressFuncType, typename ReleaseFuncType>
	void BindAbilityActions(UNeuroBaseInputConfig* InputConfig,
		UserClass* Object,
		PressFuncType PressedFunc, 
		ReleaseFuncType ReleasedFunc);
	
};

template <class UserClass, typename FuncType>
void UNeuroBaseInputComponent::BindNativeAction(UNeuroBaseInputConfig* InputConfig, const FGameplayTag& InputTag,
	ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func)
{
	check(InputConfig)
	if (const UInputAction* IA = InputConfig->FindNativeInputActionByTag(InputTag))
	{
		BindAction(IA, TriggerEvent, Object, Func);	
	}
}

template <class UserClass, typename PressFuncType, typename ReleaseFuncType>
void UNeuroBaseInputComponent::BindAbilityActions(UNeuroBaseInputConfig* InputConfig, UserClass* Object, PressFuncType PressedFunc, ReleaseFuncType ReleasedFunc)
{
	check(InputConfig)
	for (const FBaseInputAction& Action: InputConfig->AbilityInputActions)
	{
		if (Action.InputAction && Action.InputTag.IsValid())
		{
			if (PressedFunc)
			{
				BindAction(Action.InputAction, ETriggerEvent::Started, Object, PressedFunc, Action.InputTag);
			}
			
			if (ReleasedFunc)
			{
				BindAction(Action.InputAction, ETriggerEvent::Completed, Object, ReleasedFunc, Action.InputTag);
			}
		}
	}
}

