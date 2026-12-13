// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BlackoutBaseCharacter.h"
#include "Characters/BlackoutMovementComponent.h"

ABlackoutBaseCharacter::ABlackoutBaseCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UBlackoutMovementComponent>(CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = false;
}

void ABlackoutBaseCharacter::SetWantsToWalk(const bool bInWantsToWalk)
{
	GetBlackoutMovementComponentChecked()->SetWantsToWalk(bInWantsToWalk);
}

void ABlackoutBaseCharacter::SetWantsToSprint(const bool bInWantsToSprint)
{
	GetBlackoutMovementComponentChecked()->SetWantsToSprint(bInWantsToSprint);
}

bool ABlackoutBaseCharacter::GetWantsToCrouch() const
{
	return GetBlackoutMovementComponentChecked()->bWantsToCrouch;
}

bool ABlackoutBaseCharacter::GetWantsToWalk() const
{
	return GetBlackoutMovementComponentChecked()->GetWantsToWalk();
}

bool ABlackoutBaseCharacter::GetWantsToSprint() const
{
	return GetBlackoutMovementComponentChecked()->GetWantsToSprint();
}

UBlackoutMovementComponent* ABlackoutBaseCharacter::GetBlackoutMovementComponentChecked() const
{
	return CastChecked<UBlackoutMovementComponent>(GetCharacterMovement());
}

void ABlackoutBaseCharacter::UnPossessed()
{
	SetWantsToWalk(false);
	SetWantsToSprint(false);
	UnCrouch();
	
	Super::UnPossessed();
}