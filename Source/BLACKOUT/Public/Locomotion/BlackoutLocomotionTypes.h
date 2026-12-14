// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BlackoutLocomotionTypes.generated.h"

UENUM(BlueprintType)
enum class EBlackoutGait : uint8
{
	Walk,
	Jog,
	Run,
	Count UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(EBlackoutGait, EBlackoutGait::Count);

UENUM()
enum class EBlackoutGaitOverrideReason : uint8
{
	None,
	NotMoving,
	Crouched,
	NoConfig
};

USTRUCT()
struct FBlackoutGaitResolution
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere)
	EBlackoutGait Gait = EBlackoutGait::Jog;
	
	UPROPERTY(VisibleAnywhere)
	EBlackoutGaitOverrideReason OverrideReason = EBlackoutGaitOverrideReason::None;
	
	FString ToString() const;
	bool operator== (const FBlackoutGaitResolution& ) const = default;
};