// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BlackoutPlayerController.generated.h"

class UBlackoutInputComponent;
class UBlackoutInputConfig;
struct FInputActionValue;

/**
 * 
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
	void InputWalkToggle();
	void InputSprintStarted();
	void InputSprintEnded();
	void InputCrouchToggle();
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UBlackoutInputConfig> BlackoutInputConfig = nullptr;
};