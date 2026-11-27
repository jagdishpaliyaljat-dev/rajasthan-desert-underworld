// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PlayerMovementComponent.generated.h"

UENUM(BlueprintType)
enum class ERajasthanMovementGait : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Walk UMETA(DisplayName = "Walk"),
	FastWalk UMETA(DisplayName = "Fast Walk"),
	Run UMETA(DisplayName = "Jog / Run"),
	Sprint UMETA(DisplayName = "Sprint"),
	Crouch UMETA(DisplayName = "Crouch Walk"),
	Swim UMETA(DisplayName = "Swimming"),
	Climb UMETA(DisplayName = "Climbing / Mantle")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGaitChangedEvent, ERajasthanMovementGait, NewGait);

/**
 * Advanced Multi-Gait Character Movement Component Optimized for Mobile Touch Control
 */
UCLASS()
class RAJASTHANCORE_API UPlayerMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UPlayerMovementComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Sets active desired movement gait */
	UFUNCTION(BlueprintCallable, Category = "Movement")
	void SetDesiredGait(ERajasthanMovementGait InGait);

	UFUNCTION(BlueprintPure, Category = "Movement")
	ERajasthanMovementGait GetCurrentGait() const { return CurrentGait; }

	/** Movement speeds per gait (cm/s) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Speeds")
	float WalkSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Speeds")
	float FastWalkSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Speeds")
	float RunSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Speeds")
	float SprintSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Speeds")
	float CrouchGaitSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Speeds")
	float SwimGaitSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Speeds")
	float ClimbGaitSpeed;

	/** Speed transition smoothing speed for mobile */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Tuning")
	float SpeedInterpolationRate;

	UPROPERTY(BlueprintAssignable, Category = "Movement|Events")
	FOnGaitChangedEvent OnGaitChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement|State")
	ERajasthanMovementGait CurrentGait;

	float TargetSpeed;
	void UpdateGaitSpeed(float DeltaTime);
};
