// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BlackoutMovementComponent.generated.h"

UENUM(BlueprintType)
enum class EBlackoutGait : uint8
{
	Walk,
	Jog,
	Sprint
};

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
	
	void ToggleWalkIntent();
	void SetSprintIntent(const bool bEnabled);
	void ToggleCrouchIntent();
	
	UFUNCTION(BlueprintCallable)
	EBlackoutGait GetCurrentGait() const;
	
private:
	bool CanSprintInCurrentState() const;
	EBlackoutGait ResolveGait() const;
	float GetMaxSpeedForGait() const;
	
private:
	UPROPERTY(EditAnywhere, Category = "Movement Settings | Speed")
	float WalkSpeed = 150.f;
	
	UPROPERTY(EditAnywhere, Category = "Movement Settings | Speed")
	float JogSpeed = 350.f;
	
	UPROPERTY(EditAnywhere, Category = "Movement Settings | Speed")
	float SprintSpeed = 650.f;
	
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Movement Settings | Intent")
	uint8 bWantsToWalk : 1;
	
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Movement Settings | Intent")
	uint8 bWantsToSprint : 1;
		
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Movement State | Gait")
	EBlackoutGait CurrentGait = EBlackoutGait::Jog;
};