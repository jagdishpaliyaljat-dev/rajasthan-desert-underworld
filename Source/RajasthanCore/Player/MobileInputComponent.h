// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MobileInputComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVirtualJoystickMoved, float, MoveX, float, MoveY);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVirtualCameraLookDelta, float, LookYaw, float, LookPitch);

/**
 * Android Touch Input Component with Multi-Touch, Virtual Joystick Math, and Safe-Area Support
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API UMobileInputComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMobileInputComponent();

	/** Updates movement axis from virtual touch joystick */
	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void ProcessJoystickInput(const FVector2D& RawTouchOffset, float MaxStickRadius);

	/** Resets virtual joystick when finger is released */
	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void ReleaseJoystick();

	/** Processes swipe delta from right-hand camera zone */
	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void ProcessCameraSwipe(const FVector2D& TouchDelta);

	UFUNCTION(BlueprintPure, Category = "MobileInput")
	FVector2D GetMovementVector() const { return MovementVector; }

	UFUNCTION(BlueprintPure, Category = "MobileInput")
	bool IsSprintThresholdReached() const { return bSprintLocked || (MovementVector.Y >= SprintEngageThreshold); }

	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void SetSprintLock(bool bLock) { bSprintLocked = bLock; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MobileInput|Tuning")
	float JoystickDeadZone;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MobileInput|Tuning")
	float SprintEngageThreshold; // Pushing stick past 85% triggers sprint

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MobileInput|Tuning")
	float MoveSensitivity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MobileInput|Tuning")
	float CameraSwipeSensitivity;

	UPROPERTY(BlueprintAssignable, Category = "MobileInput|Events")
	FOnVirtualJoystickMoved OnJoystickMoved;

	UPROPERTY(BlueprintAssignable, Category = "MobileInput|Events")
	FOnVirtualCameraLookDelta OnCameraLookDelta;

protected:
	FVector2D MovementVector;
	bool bSprintLocked;
};
