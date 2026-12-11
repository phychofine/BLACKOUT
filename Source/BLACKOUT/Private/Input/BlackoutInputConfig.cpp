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
		return MappedInputActions.FindRef(InputTag);
	}
	
	return nullptr;
}