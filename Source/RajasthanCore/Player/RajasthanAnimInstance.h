// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PlayerMovementComponent.h"
#include "RajasthanAnimInstance.generated.h"

class ARajasthanCharacter;

/**
 * Production-Ready Animation Instance for Third-Person Rajasthan Protagonist
 * Feeds 2D Blend Spaces and State Machines for Walking, Sprinting, Crouching, and Vehicle Driving
 */
UCLASS()
class RAJASTHANCORE_API URajasthanAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	URajasthanAnimInstance();

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation|Locomotion")
	float GroundSpeed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation|Locomotion")
	float Direction; // -180 to 180 degrees for blend space strafing

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bShouldMove;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bIsFalling;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bIsCrouched;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation|Locomotion")
	bool bIsInVehicle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation|Locomotion")
	ERajasthanMovementGait MovementGait;

protected:
	UPROPERTY(Transient)
	TObjectPtr<ARajasthanCharacter> Character;
};
