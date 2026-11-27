// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/MobileInputComponent.h"

UMobileInputComponent::UMobileInputComponent()
	: JoystickDeadZone(0.12f)
	, SprintEngageThreshold(0.85f)
	, MoveSensitivity(1.0f)
	, CameraSwipeSensitivity(0.75f)
	, MovementVector(FVector2D::ZeroVector)
	, bSprintLocked(false)
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UMobileInputComponent::ProcessJoystickInput(const FVector2D& RawTouchOffset, float MaxStickRadius)
{
	if (MaxStickRadius <= 0.0f)
	{
		return;
	}

	FVector2D Normalized = RawTouchOffset / MaxStickRadius;
	float Length = Normalized.Size();

	if (Length < JoystickDeadZone)
	{
		MovementVector = FVector2D::ZeroVector;
	}
	else
	{
		// Normalize and re-scale beyond deadzone for smooth analog ramp
		float ScaledLength = (Length - JoystickDeadZone) / (1.0f - JoystickDeadZone);
		Normalized.Normalize();
		MovementVector = Normalized * FMath::Clamp(ScaledLength, 0.0f, 1.0f) * MoveSensitivity;
	}

	OnJoystickMoved.Broadcast(MovementVector.X, MovementVector.Y);
}

void UMobileInputComponent::ReleaseJoystick()
{
	MovementVector = FVector2D::ZeroVector;
	bSprintLocked = false;
	OnJoystickMoved.Broadcast(0.0f, 0.0f);
}

void UMobileInputComponent::ProcessCameraSwipe(const FVector2D& TouchDelta)
{
	const float ScaledYaw = TouchDelta.X * CameraSwipeSensitivity;
	const float ScaledPitch = TouchDelta.Y * CameraSwipeSensitivity * -1.0f; // Invert Y for natural look feel

	OnCameraLookDelta.Broadcast(ScaledYaw, ScaledPitch);
}
