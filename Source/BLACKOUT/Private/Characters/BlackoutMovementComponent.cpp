// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BlackoutMovementComponent.h"
#include "BlackoutLocomotionConfig.h"
#include "BlackoutLogChannels.h"

UBlackoutMovementComponent::UBlackoutMovementComponent()
{
	GetNavAgentPropertiesRef().bCanCrouch = true;
}

void UBlackoutMovementComponent::UpdateCharacterStateBeforeMovement(float DeltaSeconds)
{
	Super::UpdateCharacterStateBeforeMovement(DeltaSeconds);
		
	const EBlackoutGait Gait = ResolveGait();
	if (ResolvedGait != Gait)
	{
		UE_LOG(LogBlackoutMovement, Verbose, TEXT("[%s] Gait: %s -> %s"), *GetNameSafe(GetOwner()), *UEnum::GetValueAsString(ResolvedGait), *UEnum::GetValueAsString(Gait));
		ResolvedGait = Gait;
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
	
	const TOptional<float> GaitSpeed = BlackoutLocomotionConfig->FindSpeedByGait(ResolvedGait);
	if (!ensureMsgf(GaitSpeed, TEXT("[%s] has no speed for %s in locomotion config"), *GetNameSafe(GetOwner()), *UEnum::GetValueAsString(ResolvedGait)))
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
	return ResolvedGait;
}

EBlackoutGait UBlackoutMovementComponent::ResolveGait() const
{
	if (IsCrouching())
	{
		return EBlackoutGait::Walk;
	}

	if (GetWantsToSprint() && IsValid(BlackoutLocomotionConfig))
	{
		if (Velocity.Size2D() > BlackoutLocomotionConfig->GetMovingThreshold())
		{
			return EBlackoutGait::Run;
		}
	}

	if (GetWantsToWalk())
	{
		return EBlackoutGait::Walk;
	}
	
	return EBlackoutGait::Jog;
}