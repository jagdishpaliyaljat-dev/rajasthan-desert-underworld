// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/RajasthanNPCCharacter.h"

ARajasthanNPCCharacter::ARajasthanNPCCharacter()
	: AwarenessState(ERajasthanNPCAwarenessState::Idle)
{
	PrimaryActorTick.bCanEverTick = false; // Event-driven AI for mobile performance
}

void ARajasthanNPCCharacter::SetAwarenessState(ERajasthanNPCAwarenessState NewState)
{
	AwarenessState = NewState;
}

FText ARajasthanNPCCharacter::GetRandomDialogueLine() const
{
	if (AmbientDialogueLines.Num() > 0)
	{
		const int32 Index = FMath::RandRange(0, AmbientDialogueLines.Num() - 1);
		return AmbientDialogueLines[Index];
	}
	return FText::FromString(TEXT("Ram Ram bhai!"));
}
