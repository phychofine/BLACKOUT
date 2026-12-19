// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BlackoutBaseCharacter.generated.h"

class UBlackoutMovementComponent;

UCLASS(Abstract)
class BLACKOUT_API ABlackoutBaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ABlackoutBaseCharacter(const FObjectInitializer& ObjectInitializer);
	void ToggleWalk();
	void StartSprint();
	void StopSprint();
	void ToggleCrouch();

private:
	UBlackoutMovementComponent* GetBlackoutMovementComponentChecked() const;
};