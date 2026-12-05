// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BlackoutInputConfig.h"
#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"
#include "BlackoutInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class BLACKOUT_API UBlackoutInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
public:
	template<class UserClass, typename FuncType>
	void BindActions(const UBlackoutInputConfig& InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, 
					 UserClass* Object, FuncType Func)
	{
		const UInputAction* Action = InputConfig.FindInputActionByTag(InputTag);
		if (!ensureMsgf(Action, TEXT("Missing Input Action: %s"), *InputTag.ToString()))
		{
			return;
		}
		
		BindAction(Action, TriggerEvent, Object, Func);
	}
};
