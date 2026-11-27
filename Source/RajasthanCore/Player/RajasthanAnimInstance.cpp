// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/RajasthanAnimInstance.h"
#include "Player/RajasthanCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

URajasthanAnimInstance::URajasthanAnimInstance()
	: GroundSpeed(0.0f)
	, Direction(0.0f)
	, bShouldMove(false)
	, bIsFalling(false)
	, bIsCrouched(false)
	, bIsInVehicle(false)
	, MovementGait(ERajasthanMovementGait::Idle)
	, Character(nullptr)
{
}

void URajasthanAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	Character = Cast<ARajasthanCharacter>(TryGetPawnOwner());
}

void URajasthanAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!Character)
	{
		Character = Cast<ARajasthanCharacter>(TryGetPawnOwner());
		if (!Character)
		{
			return;
		}
	}

	UCharacterMovementComponent* MoveComp = Character->GetCharacterMovement();
	if (!MoveComp)
	{
		return;
	}

	const FVector Velocity = MoveComp->Velocity;
	GroundSpeed = Velocity.Size2D();
	bIsFalling = MoveComp->IsFalling();
	bIsCrouched = Character->bIsCrouched;
	bIsInVehicle = Character->IsInVehicle();

	const float AccelerationSize = MoveComp->GetCurrentAcceleration().Size2D();
	bShouldMove = (GroundSpeed > 3.0f) && (AccelerationSize > 0.0f);

	if (bShouldMove)
	{
		Direction = CalculateDirection(Velocity, Character->GetActorRotation());
	}
	else
	{
		Direction = 0.0f;
	}

	// Classify gait based on ground speed
	if (!bShouldMove)
	{
		MovementGait = ERajasthanMovementGait::Idle;
	}
	else if (bIsCrouched)
	{
		MovementGait = ERajasthanMovementGait::Crouch;
	}
	else if (GroundSpeed > 600.0f)
	{
		MovementGait = ERajasthanMovementGait::Sprint;
	}
	else if (GroundSpeed > 300.0f)
	{
		MovementGait = ERajasthanMovementGait::Run;
	}
	else
	{
		MovementGait = ERajasthanMovementGait::Walk;
	}
}
