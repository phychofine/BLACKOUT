// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BlackoutMovementComponent.generated.h"

/**
 * 
 */
UCLASS()
class BLACKOUT_API UBlackoutMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UBlackoutMovementComponent();
	
	void SetWantsToWalk(const bool bInWantsToWalk);
	void SetWantsToSprint(const bool bInWantsToSprint);
	bool GetWantsToWalk() const;
	bool GetWantsToSprint() const;
	
private:
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Blackout character movement runtime")
	uint8 bWantsToWalk : 1;
	
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Blackout character movement runtime")
	uint8 bWantsToSprint : 1;
};
