// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BlackoutMovementComponent.h"
#include "BlackoutLogChannels.h"

UBlackoutMovementComponent::UBlackoutMovementComponent()
{
	GetNavAgentPropertiesRef().bCanCrouch = true;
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