// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/PlayerMovementComponent.h"

UPlayerMovementComponent::UPlayerMovementComponent()
	: WalkSpeed(200.0f)
	, FastWalkSpeed(350.0f)
	, RunSpeed(520.0f)
	, SprintSpeed(760.0f)
	, CrouchGaitSpeed(180.0f)
	, SwimGaitSpeed(250.0f)
	, ClimbGaitSpeed(150.0f)
	, SpeedInterpolationRate(8.0f)
	, CurrentGait(ERajasthanMovementGait::Run)
	, TargetSpeed(520.0f)
{
	bUseControllerDesiredRotation = true;
	bOrientRotationToMovement = false;
	RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	MaxWalkSpeed = RunSpeed;
	MaxWalkSpeedCrouched = CrouchGaitSpeed;
	BrakingDecelerationWalking = 1800.0f;
	GroundFriction = 7.0f;
}

void UPlayerMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateGaitSpeed(DeltaTime);
}

void UPlayerMovementComponent::SetDesiredGait(ERajasthanMovementGait InGait)
{
	if (CurrentGait != InGait)
	{
		CurrentGait = InGait;

		switch (CurrentGait)
		{
		case ERajasthanMovementGait::Idle:
			TargetSpeed = 0.0f;
			break;
		case ERajasthanMovementGait::Walk:
			TargetSpeed = WalkSpeed;
			break;
		case ERajasthanMovementGait::FastWalk:
			TargetSpeed = FastWalkSpeed;
			break;
		case ERajasthanMovementGait::Run:
			TargetSpeed = RunSpeed;
			break;
		case ERajasthanMovementGait::Sprint:
			TargetSpeed = SprintSpeed;
			break;
		case ERajasthanMovementGait::Crouch:
			TargetSpeed = CrouchGaitSpeed;
			break;
		case ERajasthanMovementGait::Swim:
			TargetSpeed = SwimGaitSpeed;
			break;
		case ERajasthanMovementGait::Climb:
			TargetSpeed = ClimbGaitSpeed;
			break;
		}

		OnGaitChanged.Broadcast(CurrentGait);
	}
}

void UPlayerMovementComponent::UpdateGaitSpeed(float DeltaTime)
{
	if (!FMath::IsNearlyEqual(MaxWalkSpeed, TargetSpeed, 1.0f))
	{
		MaxWalkSpeed = FMath::FInterpTo(MaxWalkSpeed, TargetSpeed, DeltaTime, SpeedInterpolationRate);
	}
}
