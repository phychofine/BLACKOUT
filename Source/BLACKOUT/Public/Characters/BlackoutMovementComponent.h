// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Locomotion/BlackoutLocomotionTypes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BlackoutMovementComponent.generated.h"

class UBlackoutLocomotionConfig;

/**
 * 
 */
UCLASS()
class BLACKOUT_API UBlackoutMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UBlackoutMovementComponent();
	
	virtual void UpdateCharacterStateBeforeMovement(float DeltaSeconds) override;
	virtual float GetMaxSpeed() const override;
	
	void SetWantsToWalk(const bool bInWantsToWalk);
	void SetWantsToSprint(const bool bInWantsToSprint);
	bool GetWantsToWalk() const;
	bool GetWantsToSprint() const;
	
	EBlackoutGait GetResolvedGait() const;
	
private:
	FBlackoutGaitResolution ResolveGait() const;
	FString GetIntentString() const;
	
private:
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Blackout character movement runtime")
	uint8 bWantsToWalk : 1;
	
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Blackout character movement runtime")
	uint8 bWantsToSprint : 1;
	
	UPROPERTY(EditDefaultsOnly, Category = "Blackout character gait settings")
	TObjectPtr<const UBlackoutLocomotionConfig> BlackoutLocomotionConfig;
	
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Blackout character movement runtime")
	FBlackoutGaitResolution GaitResolution;
};