// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Vehicles/RajasthanVehicleTypes.h"
#include "RajasthanVehiclePhysicsComponent.generated.h"

/**
 * Advanced Vehicle Physics Component handling tire grip, drifting, weight transfer, and desert terrain
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehiclePhysicsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehiclePhysicsComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetSteeringInput(float Value);
	void SetBrakeInput(float Value);
	void SetHandbrakeInput(bool bValue);

	/** Sets driving surface (Asphalt, SandDunes, GravelDirt) */
	UFUNCTION(BlueprintCallable, Category = "Vehicle|Physics")
	void SetDrivingSurface(ERajasthanDrivingSurface Surface);

	UFUNCTION(BlueprintPure, Category = "Vehicle|Physics")
	bool IsDrifting() const { return bIsDrifting; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Physics")
	float GetLateralSlipAngle() const { return LateralSlipAngle; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics")
	float CurrentSteeringAngle = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics")
	float CurrentBrakeForce = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics")
	bool bHandbrake = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics")
	ERajasthanDrivingSurface CurrentSurface = ERajasthanDrivingSurface::Asphalt;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics")
	bool bIsDrifting = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics")
	float LateralSlipAngle = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics")
	float SurfaceFrictionMultiplier = 1.0f;

	void CalculateTireFrictionAndForces(float DeltaTime);
};
