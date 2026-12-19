// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/BlackoutGameplayTags.h"

namespace BlackoutInputTags
{
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputMove, "Blackout.InputTag.Move");
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputLook, "Blackout.InputTag.Look");
	
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputWalk, "Blackout.InputTag.Walk");
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputSprint, "Blackout.InputTag.Sprint");
	UE_DEFINE_GAMEPLAY_TAG(BlackoutInputCrouch, "Blackout.InputTag.Crouch");
}