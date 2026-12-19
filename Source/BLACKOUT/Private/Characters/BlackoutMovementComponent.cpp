// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BlackoutMovementComponent.h"

UBlackoutMovementComponent::UBlackoutMovementComponent()
{
	GetNavAgentPropertiesRef().bCanCrouch = true;
}

void UBlackoutMovementComponent::UpdateCharacterStateBeforeMovement(float DeltaSeconds)
{
	Super::UpdateCharacterStateBeforeMovement(DeltaSeconds);
	
	const EBlackoutGait ResolvedGait = ResolveGait();
	if (ResolvedGait != CurrentGait)
	{
		CurrentGait = ResolvedGait;
	}
}

float UBlackoutMovementComponent::GetMaxSpeedForGait() const
{
	switch (CurrentGait)
	{
	case EBlackoutGait::Walk:
		return WalkSpeed;
	case EBlackoutGait::Jog:
		return JogSpeed;
	case EBlackoutGait::Sprint:
		return SprintSpeed;
	default:
		// Unhandled EBlackoutGait: a gait was added to the enum without a speed here.
		// Halts in builds with checks enabled; without checks the character falls back to zero speed
		checkNoEntry();
		return 0.f;
	}
}

float UBlackoutMovementComponent::GetMaxSpeed() const
{
	if (!IsMovingOnGround() || IsCrouching())
	{
		return Super::GetMaxSpeed();
	}
		
	return GetMaxSpeedForGait();
}

EBlackoutGait UBlackoutMovementComponent::ResolveGait() const
{
	if (IsCrouching())
	{
		return EBlackoutGait::Walk;
	}

	if (bWantsToSprint && CanSprintInCurrentState())
	{
		return EBlackoutGait::Sprint;
	}
	
	return bWantsToWalk ? EBlackoutGait::Walk : EBlackoutGait::Jog;
}

void UBlackoutMovementComponent::ToggleWalkIntent()
{
	bWantsToWalk = !bWantsToWalk;
}

void UBlackoutMovementComponent::SetSprintIntent(const bool bEnabled)
{
	bWantsToSprint = bEnabled;
}

void UBlackoutMovementComponent::ToggleCrouchIntent()
{
	bWantsToCrouch = !bWantsToCrouch;
}

EBlackoutGait UBlackoutMovementComponent::GetCurrentGait() const
{
	return CurrentGait;
}

bool UBlackoutMovementComponent::CanSprintInCurrentState() const
{
	return IsMovingOnGround() && !IsCrouching();
}