// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/BlackoutInputConfig.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Misc/DataValidation.h"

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

#if WITH_EDITOR
EDataValidationResult UBlackoutInputConfig::IsDataValid(class FDataValidationContext& Context) const
{
	EDataValidationResult Result = CombineDataValidationResults(EDataValidationResult::Valid, Super::IsDataValid(Context));
	
	if (!IsValid(InputMappingContext))
	{
		Result = EDataValidationResult::Invalid;
		Context.AddError(FText::FromString("InputMappingContext is null for input confing"));
	}
		
	for (const auto& [InputTag, InputAction] : MappedInputActions)
	{
		// Checked first: an empty entry would also trigger both checks below and report duplicate errors
		// At most one empty entry can exist, since TMap keys are unique
		if (!InputTag.IsValid() && !InputAction.Get())
		{
			Result = EDataValidationResult::Invalid;
			Context.AddError(FText::FromString("Input Action Mapping has empty line"));
			continue;
		}
		
		if (!InputAction.Get())
		{
			Result = EDataValidationResult::Invalid;
			Context.AddError(FText::Format(FText::FromString("Input Action is invalid for tag: {0}"),
				FText::FromName(InputTag.GetTagName())));
		}
		
		if (!InputTag.IsValid())
		{
			Result = EDataValidationResult::Invalid;
			Context.AddError(FText::Format(FText::FromString("Input Tag is invalid for Input Action {0}"),
				FText::FromString(GetNameSafe(InputAction))));
		}

		const auto IsActionMapping = [&InputAction](const FEnhancedActionKeyMapping& Mapping)
		{
			return Mapping.Action == InputAction;
		};

		if (IsValid(InputAction.Get()) && IsValid(InputMappingContext) && !InputMappingContext->GetMappings().ContainsByPredicate(IsActionMapping))
		{
			Context.AddWarning(FText::Format(FText::FromString("Input Action {0} is not mapped in {1}"),
				FText::FromString(GetNameSafe(InputAction)),
				FText::FromString(GetNameSafe(InputMappingContext))));
		}
	}
		
	return Result;
}
#endif