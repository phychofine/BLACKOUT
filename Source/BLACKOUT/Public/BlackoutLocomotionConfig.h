// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BlackoutLocomotionConfig.generated.h"

enum class EBlackoutGait : uint8;
/**
 * 
 */
UCLASS()
class BLACKOUT_API UBlackoutLocomotionConfig : public UDataAsset
{
	GENERATED_BODY()
	
public:	
	
#if WITH_EDITOR	
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
	
	TOptional<float> FindSpeedByGait(const EBlackoutGait Gait) const;
	float GetCrouchSpeed() const;
	float GetMovingThreshold() const;
	
private:
	UPROPERTY(EditAnywhere, Category = "Gait Settings")
	TMap<EBlackoutGait, float> GaitSettings;
	
	UPROPERTY(EditAnywhere, meta = (ClampMin = "0") , Category = "General Locomotion Settings")
	float CrouchSpeed = 0.0f;
	
	UPROPERTY(EditAnywhere, meta = (ClampMin = "0"), Category = "General Locomotion Settings")
	float MovingThreshold = 0.0f;
};