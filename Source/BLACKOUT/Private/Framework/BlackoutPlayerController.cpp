// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/BlackoutPlayerController.h"
#include "BlackoutLogChannels.h"
#include "InputMappingContext.h"
#include "Input/BlackoutInputConfig.h"
#include "Input/BlackoutGameplayTags.h"
#include "Input/BlackoutInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Characters/BlackoutBaseCharacter.h"
#include "Characters/BlackoutMovementComponent.h"

void ABlackoutPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UE_LOG(LogBlackoutInput, Log, TEXT("SetupInputComponent"));
	
	UBlackoutInputComponent* BlackoutInputComponent = Cast<UBlackoutInputComponent>(InputComponent);
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (!ensureMsgf(IsValid(BlackoutInputComponent), TEXT("Invalid BlackoutInputComponent")) ||
		!ensureMsgf(IsValid(InputSubsystem), TEXT("Invalid EnhancedInputLocalPlayerSubsystem")))
	{
		return;
	}
	
	if (!ensureMsgf(IsValid(BlackoutInputConfig), TEXT("Invalid BlackoutInputConfig")))
	{
		return;
	}
	
	const UInputMappingContext* MappingContext = BlackoutInputConfig->GetInputMappingContext();
	if (!ensureMsgf(IsValid(MappingContext), TEXT("Invalid InputMappingContext")))
	{
		return;
	}
	
	InputSubsystem->AddMappingContext(MappingContext,0);
	BindPlayerInputs(BlackoutInputComponent, BlackoutInputConfig);
}

void ABlackoutPlayerController::BindPlayerInputs(UBlackoutInputComponent* Input,
	const UBlackoutInputConfig* Config)
{
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputMove, ETriggerEvent::Triggered, this, &ABlackoutPlayerController::InputMove);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputLook, ETriggerEvent::Triggered, this, &ABlackoutPlayerController::InputLook);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputWalkToggle, ETriggerEvent::Started, this, &ABlackoutPlayerController::InputWalkToggle);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputSprint, ETriggerEvent::Started, this, &ABlackoutPlayerController::InputSprintStarted);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputSprint, ETriggerEvent::Completed, this, &ABlackoutPlayerController::InputSprintEnded);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputSprint, ETriggerEvent::Canceled, this, &ABlackoutPlayerController::InputSprintEnded);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputCrouchToggle, ETriggerEvent::Started, this, &ABlackoutPlayerController::InputCrouchToggle);
}

void ABlackoutPlayerController::InputMove(const FInputActionValue& Value)
{
	APawn* BlackoutPawn = GetPawn();
	if (!IsValid(BlackoutPawn))
	{
		return;
	}
	
	const FVector2D Axes = Value.Get<FVector2D>();
	const FRotator ViewYaw = FRotator(0.f, GetControlRotation().Yaw, 0.0f);
	const FRotationMatrix Basis = FRotationMatrix(ViewYaw);
	
	BlackoutPawn->AddMovementInput(Basis.GetUnitAxis(EAxis::X), Axes.Y);
	BlackoutPawn->AddMovementInput(Basis.GetUnitAxis(EAxis::Y), Axes.X);
}

void ABlackoutPlayerController::InputLook(const FInputActionValue& Value)
{
	AddYawInput(Value.Get<FVector2D>().X);
	AddPitchInput(Value.Get<FVector2D>().Y);
}

void ABlackoutPlayerController::InputWalkToggle()
{
	if (ABlackoutBaseCharacter* BlackoutBaseCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		bool bWantsToWalk = BlackoutBaseCharacter->GetWantsToWalk();
		BlackoutBaseCharacter->SetWantsToWalk(!bWantsToWalk);
	}
}

void ABlackoutPlayerController::InputSprintStarted()
{
	if (ABlackoutBaseCharacter* BlackoutBaseCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		BlackoutBaseCharacter->SetWantsToSprint(true);
	}
}

void ABlackoutPlayerController::InputSprintEnded()
{
	if (ABlackoutBaseCharacter* BlackoutBaseCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		BlackoutBaseCharacter->SetWantsToSprint(false);
	}
}

void ABlackoutPlayerController::InputCrouchToggle()
{
	if (ABlackoutBaseCharacter* BlackoutBaseCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		if (BlackoutBaseCharacter->IsCrouched() || BlackoutBaseCharacter->GetWantsToCrouch())
		{
			BlackoutBaseCharacter->UnCrouch();
			return;
		}
		BlackoutBaseCharacter->Crouch();
	}
}