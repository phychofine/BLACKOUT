// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/BlackoutInputConfig.h"

TObjectPtr<const UInputMappingContext> UBlackoutInputConfig::GetInputMappingContext() const
{
	return InputMappingContext;
}

const UInputAction* UBlackoutInputConfig::FindInputActionByTag(const FGameplayTag& InputTag) const
{
	if (InputTag.IsValid())
	{
		for (const auto& Action : MappedInputActions)
		{
			if (Action.Key == InputTag)
			{
				return Action.Value;
			}
		}
	}
	
	return nullptr;
}