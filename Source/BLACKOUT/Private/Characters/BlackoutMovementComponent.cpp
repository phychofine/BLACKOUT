// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BlackoutMovementComponent.h"
#include "Locomotion/BlackoutLocomotionConfig.h"
#include "BlackoutLogChannels.h"

UBlackoutMovementComponent::UBlackoutMovementComponent()
{
	GetNavAgentPropertiesRef().bCanCrouch = true;
}

void UBlackoutMovementComponent::UpdateCharacterStateBeforeMovement(float DeltaSeconds)
{
	Super::UpdateCharacterStateBeforeMovement(DeltaSeconds);
		
	const FBlackoutGaitResolution LastResolution = ResolveGait();
	const FBlackoutGaitResolution PreviousResolution = GaitResolution;
	
	GaitResolution = LastResolution;
	if (LastResolution != PreviousResolution)
	{
		UE_LOG(LogBlackoutMovement, Log, TEXT("[F %llu] %s  %s -> %s | want: %s | %.0f / %.0f"),
			GFrameCounter, *GetNameSafe(GetOwner()), *PreviousResolution.ToString(), *LastResolution.ToString(),
			*GetIntentString(), Velocity.Size2D(), GetMaxSpeed());
	}
}

float UBlackoutMovementComponent::GetMaxSpeed() const
{	
	if (!ensureMsgf(BlackoutLocomotionConfig, TEXT("BlackoutLocomotionConfig for [%s] is invalid"), *GetNameSafe(GetOwner())))
	{
		return Super::GetMaxSpeed();
	}
	
	if (!IsMovingOnGround())
	{
		return Super::GetMaxSpeed();
	}
	
	if (IsCrouching())
	{
		return BlackoutLocomotionConfig->GetCrouchSpeed();
	}
	
	const TOptional<float> GaitSpeed = BlackoutLocomotionConfig->FindSpeedByGait(GaitResolution.Gait);
	if (!ensureMsgf(GaitSpeed, TEXT("[%s] has no speed for %s in locomotion config"), *GetNameSafe(GetOwner()), *UEnum::GetValueAsString(GaitResolution.Gait)))
	{
		return Super::GetMaxSpeed();
	}
	
	return *GaitSpeed;
}

void UBlackoutMovementComponent::SetWantsToWalk(const bool bInWantsToWalk)
{
	if (bWantsToWalk == bInWantsToWalk)
	{
		return;
	}
	
	bWantsToWalk = bInWantsToWalk;
	UE_LOG(LogBlackoutMovement, Verbose, TEXT("[%s] WantsToWalk: %s"), *GetNameSafe(GetOwner()), bWantsToWalk ? TEXT("True") : TEXT("False"));
}

void UBlackoutMovementComponent::SetWantsToSprint(const bool bInWantsToSprint)
{
	if (bWantsToSprint == bInWantsToSprint)
	{
		return;
	}
	
	bWantsToSprint = bInWantsToSprint;
	UE_LOG(LogBlackoutMovement, Verbose, TEXT("[%s] WantsToSprint: %s"), *GetNameSafe(GetOwner()), bWantsToSprint ? TEXT("True") : TEXT("False"));
}

bool UBlackoutMovementComponent::GetWantsToWalk() const
{
	return bWantsToWalk;
}

bool UBlackoutMovementComponent::GetWantsToSprint() const
{
	return bWantsToSprint;
}

EBlackoutGait UBlackoutMovementComponent::GetResolvedGait() const
{
	return GaitResolution.Gait;
}

FBlackoutGaitResolution UBlackoutMovementComponent::ResolveGait() const
{
	FBlackoutGaitResolution Resolution = FBlackoutGaitResolution();

	if (IsCrouching())
	{
		Resolution.Gait = EBlackoutGait::Walk;
		if (GetWantsToSprint())
		{
			Resolution.OverrideReason = EBlackoutGaitOverrideReason::Crouched;
		}
		
		return Resolution;
	}

	if (GetWantsToSprint())
	{
		if (!IsValid(BlackoutLocomotionConfig))
		{
			Resolution.OverrideReason = EBlackoutGaitOverrideReason::NoConfig;
		}
		else if (Velocity.Size2D() <= BlackoutLocomotionConfig->GetMovingThreshold())
		{
			Resolution.OverrideReason = EBlackoutGaitOverrideReason::NotMoving;
		}
		else
		{
			Resolution.Gait = EBlackoutGait::Run;
			return Resolution;
		}
	}

	if (GetWantsToWalk())
	{
		Resolution.Gait = EBlackoutGait::Walk;
	}
	
	return Resolution;
}

FString UBlackoutMovementComponent::GetIntentString() const
{
	// At most three entries: inline storage avoids a heap allocation for the array itself.
	TArray<FString, TInlineAllocator<3>> Intents;

	if (bWantsToWalk)
	{
		Intents.Add(TEXT("Walk"));
	}
	if (bWantsToSprint)
	{
		Intents.Add(TEXT("Sprint"));
	}
	if (bWantsToCrouch)
	{
		Intents.Add(TEXT("Crouch"));
	}

	// Join puts the separator only between entries, so no leading or trailing '+'.
	return Intents.IsEmpty() ? FString(TEXT("-")) : FString::Join(Intents, TEXT("+"));
}