// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BlackoutBaseCharacter.h"
#include "Characters/BlackoutMovementComponent.h"

ABlackoutBaseCharacter::ABlackoutBaseCharacter(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer.SetDefaultSubobjectClass<UBlackoutMovementComponent>(CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABlackoutBaseCharacter::ToggleWalk()
{
	GetBlackoutMovementComponentChecked()->ToggleWalkIntent();
}

void ABlackoutBaseCharacter::StartSprint()
{
	GetBlackoutMovementComponentChecked()->SetSprintIntent(true);
}

void ABlackoutBaseCharacter::StopSprint()
{
	GetBlackoutMovementComponentChecked()->SetSprintIntent(false);
}

void ABlackoutBaseCharacter::ToggleCrouch()
{
	GetBlackoutMovementComponentChecked()->ToggleCrouchIntent();
}

UBlackoutMovementComponent* ABlackoutBaseCharacter::GetBlackoutMovementComponentChecked() const
{
	return CastChecked<UBlackoutMovementComponent>(GetCharacterMovement(), ECastCheckedType::NullChecked);
}