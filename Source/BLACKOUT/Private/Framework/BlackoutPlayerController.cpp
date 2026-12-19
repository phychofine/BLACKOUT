// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/BlackoutPlayerController.h"
#include "Characters/BlackoutBaseCharacter.h"
#include "Input/BlackoutGameplayTags.h"
#include "Input/BlackoutInputComponent.h"
#include "EnhancedInputSubsystems.h"

void ABlackoutPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!IsValid(LocalPlayer))
	{
		return;
	}
	
	UBlackoutInputComponent* BlackoutInputComponent = Cast<UBlackoutInputComponent>(InputComponent);
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	
	if (!ensureMsgf(IsValid(BlackoutInputComponent), TEXT("%s: UEnhancedInputLocalPlayerSubsystem not found on local player '%s"), *GetNameSafe(this), *GetNameSafe(LocalPlayer)) ||
		!ensureMsgf(IsValid(InputSubsystem), TEXT("InputSubsystem isn`t valid")))
	{
		return;
	}
	
	if (!ensureMsgf(IsValid(BlackoutInputConfig), TEXT("%s: BlackoutInputConfig is not set. Assign it in the controller Blueprint defaults"), *GetNameSafe(this)))
	{
		return;
	}
	
	const UInputMappingContext* MappingContext = BlackoutInputConfig->GetInputMappingContext();
	if (!ensureMsgf(MappingContext, TEXT("Input config '%s' has no Input Mapping Context"), *GetNameSafe(BlackoutInputConfig)))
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
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputWalk, ETriggerEvent::Started, this, &ABlackoutPlayerController::InputWalk);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputSprint, ETriggerEvent::Started, this, &ABlackoutPlayerController::InputSprintStarted);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputSprint, ETriggerEvent::Completed, this, &ABlackoutPlayerController::InputSprintCompleted);
	Input->BindActions(*Config, BlackoutInputTags::BlackoutInputCrouch, ETriggerEvent::Started, this, &ABlackoutPlayerController::InputCrouch);
}

void ABlackoutPlayerController::InputMove(const FInputActionValue& Value)
{
	ABlackoutBaseCharacter* BlackoutBaseCharacter = GetPawn<ABlackoutBaseCharacter>();
	if (!IsValid(BlackoutBaseCharacter))
	{
		return;
	}
	
	const FVector2D Axes = Value.Get<FVector2D>();
	const FRotator ViewYaw = FRotator(0.f, GetControlRotation().Yaw, 0.0f);
	const FRotationMatrix Basis = FRotationMatrix(ViewYaw);
	
	BlackoutBaseCharacter->AddMovementInput(Basis.GetUnitAxis(EAxis::X), Axes.Y);
	BlackoutBaseCharacter->AddMovementInput(Basis.GetUnitAxis(EAxis::Y), Axes.X);
}

void ABlackoutPlayerController::InputLook(const FInputActionValue& Value)
{
	AddYawInput(Value.Get<FVector2D>().X);
	AddPitchInput(Value.Get<FVector2D>().Y);
}

void ABlackoutPlayerController::InputWalk()
{
	if (auto* BlackoutCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		BlackoutCharacter->ToggleWalk();
	}
}

void ABlackoutPlayerController::InputSprintStarted()
{
	if (auto* BlackoutCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		BlackoutCharacter->StartSprint();
	}
}

void ABlackoutPlayerController::InputSprintCompleted()
{
	if (auto* BlackoutCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		BlackoutCharacter->StopSprint();
	}
}

void ABlackoutPlayerController::InputCrouch()
{
	if (auto* BlackoutCharacter = GetPawn<ABlackoutBaseCharacter>())
	{
		BlackoutCharacter->ToggleCrouch();
	}	
}