// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/BlackoutGameplayTags.h"

namespace BlackoutInputTags
{
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputMove, "Blackout.InputTag.Move");
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputLook, "Blackout.InputTag.Look");
	
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputWalkToggle, "Blackout.InputTag.WalkToggle");
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputSprint, "Blackout.InputTag.Sprint");
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputCrouchToggle, "Blackout.InputTag.CrouchToggle");
}