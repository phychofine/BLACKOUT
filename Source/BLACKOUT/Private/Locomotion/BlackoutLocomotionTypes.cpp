// Fill out your copyright notice in the Description page of Project Settings.

#include "Locomotion/BlackoutLocomotionTypes.h"
#include "UObject/Class.h"

FString FBlackoutGaitResolution::ToString() const
{
	// Short enum names ("Run"), unlike UEnum::GetValueAsString ("EBlackoutGait::Run").
	const FString GaitName = StaticEnum<EBlackoutGait>()->GetNameStringByValue(static_cast<int64>(Gait));

	// No override: the reason adds nothing to the line.
	if (OverrideReason == EBlackoutGaitOverrideReason::None)
	{
		return GaitName;
	}

	const FString ReasonName = StaticEnum<EBlackoutGaitOverrideReason>()->GetNameStringByValue(static_cast<int64>(OverrideReason));
	return FString::Printf(TEXT("%s (%s)"), *GaitName, *ReasonName);
}