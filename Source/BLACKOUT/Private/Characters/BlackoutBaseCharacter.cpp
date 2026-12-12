// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BlackoutBaseCharacter.h"
#include "Characters/BlackoutMovementComponent.h"

ABlackoutBaseCharacter::ABlackoutBaseCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UBlackoutMovementComponent>(CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = false;
}