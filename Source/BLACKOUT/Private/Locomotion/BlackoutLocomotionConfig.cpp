// Fill out your copyright notice in the Description page of Project Settings.


#include "Locomotion/BlackoutLocomotionConfig.h"
#include "Locomotion/BlackoutLocomotionTypes.h"
#include "Misc/DataValidation.h"

#if WITH_EDITOR
EDataValidationResult UBlackoutLocomotionConfig::IsDataValid(class FDataValidationContext& Context) const
{
	EDataValidationResult Result = CombineDataValidationResults(Super::IsDataValid(Context), EDataValidationResult::Valid);

	if (GaitSettings.IsEmpty())
	{
		Result = EDataValidationResult::Invalid;
		Context.AddError(FText::FromString(TEXT("GaitSettings is empry")));
	}

	for (EBlackoutGait Gait : TEnumRange<EBlackoutGait>())
	{
		if (!GaitSettings.Contains(Gait))
		{
			Result = EDataValidationResult::Invalid;
			Context.AddError(FText::Format(FText::FromString(TEXT("No {0} in Gait Settings")), UEnum::GetDisplayValueAsText(Gait)));
		}	
	}
	
	return Result;
}
#endif

TOptional<float> UBlackoutLocomotionConfig::FindSpeedByGait(const EBlackoutGait Gait) const
{
	if (const float* Speed = GaitSettings.Find(Gait))
	{
		return *Speed;
	}
	
	return TOptional<float>();
}

float UBlackoutLocomotionConfig::GetCrouchSpeed() const
{
	return CrouchSpeed;
}

float UBlackoutLocomotionConfig::GetMovingThreshold() const
{
	return MovingThreshold;
}