// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "BlackoutInputConfig.generated.h"

class UInputMappingContext;
class UInputAction;

/**
 * 
 */
UCLASS()
class BLACKOUT_API UBlackoutInputConfig : public UDataAsset
{
	GENERATED_BODY()
	
public:
	TObjectPtr<const UInputMappingContext> GetInputMappingContext() const;
	const UInputAction* FindInputActionByTag(const FGameplayTag& InputTag) const;
	
#if WITH_EDITOR
	/**
	 * Validates the input mapping context and every entry of MappedInputActions.
	 * Runs on asset save and on manual Validate. Reports errors only: it does not block saving.
	 */
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
	
private:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<const UInputMappingContext> InputMappingContext = nullptr;
	
	UPROPERTY(EditDefaultsOnly, meta = (Categories = "Blackout.InputTag"), Category = "Input")
	TMap<FGameplayTag, TObjectPtr<const UInputAction>> MappedInputActions;
};