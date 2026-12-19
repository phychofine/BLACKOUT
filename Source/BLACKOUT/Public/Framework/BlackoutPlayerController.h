// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BlackoutPlayerController.generated.h"

class UBlackoutInputComponent;
class UBlackoutInputConfig;
struct FInputActionValue;

/**
 * Player-side input owner: adds the mapping context, binds input actions by gameplay tag
 * and forwards movement intent to the possessed character
 * It holds no movement state, gait is resolved by UBlackoutMovementComponent
 */
UCLASS()
class BLACKOUT_API ABlackoutPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void SetupInputComponent() override;
	
private:
	void BindPlayerInputs(UBlackoutInputComponent* Input, const UBlackoutInputConfig* Config);
	void InputMove(const FInputActionValue& Value);
	void InputLook(const FInputActionValue& Value);
	void InputWalk();
	void InputSprintStarted();
	void InputSprintCompleted();
	void InputCrouch();
	
private:
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBlackoutInputConfig> BlackoutInputConfig;
};