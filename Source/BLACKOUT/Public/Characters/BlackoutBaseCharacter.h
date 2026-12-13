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
	
	void SetWantsToWalk(const bool bInWantsToWalk);
	void SetWantsToSprint(const bool bInWantsToSprint);
	
	bool GetWantsToCrouch() const;
	bool GetWantsToWalk() const;
	bool GetWantsToSprint() const;
		
	virtual void UnPossessed() override;
	
private:
	UBlackoutMovementComponent* GetBlackoutMovementComponentChecked() const;
};
