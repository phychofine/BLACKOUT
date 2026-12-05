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
	
private:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<const UInputMappingContext> InputMappingContext = nullptr;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TMap<FGameplayTag, TObjectPtr<const UInputAction>> MappedInputActions;
};
