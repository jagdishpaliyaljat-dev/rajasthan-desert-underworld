// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehiclePhysicsComponent.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "Components/SkeletalMeshComponent.h"

URajasthanVehiclePhysicsComponent::URajasthanVehiclePhysicsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void URajasthanVehiclePhysicsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	CalculateTireFrictionAndForces(DeltaTime);
}

void URajasthanVehiclePhysicsComponent::SetSteeringInput(float Value)
{
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	float MaxAngle = Owner ? Owner->PerformanceSpecs.SteerAngleMax : 35.0f;
	CurrentSteeringAngle = Value * MaxAngle;
}

void URajasthanVehiclePhysicsComponent::SetBrakeInput(float Value)
{
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	float MaxBrake = Owner ? Owner->PerformanceSpecs.BrakeForce : 4000.0f;
	CurrentBrakeForce = Value * MaxBrake;
}

void URajasthanVehiclePhysicsComponent::SetHandbrakeInput(bool bValue)
{
	bHandbrake = bValue;
}

void URajasthanVehiclePhysicsComponent::SetDrivingSurface(ERajasthanDrivingSurface Surface)
{
	CurrentSurface = Surface;
	switch (CurrentSurface)
	{
	case ERajasthanDrivingSurface::Asphalt:
		SurfaceFrictionMultiplier = 1.0f;
		break;
	case ERajasthanDrivingSurface::SandDunes:
		SurfaceFrictionMultiplier = 0.55f; // Thar Desert sliding
		break;
	case ERajasthanDrivingSurface::GravelDirt:
		SurfaceFrictionMultiplier = 0.80f;
		break;
	case ERajasthanDrivingSurface::RockyTerrain:
		SurfaceFrictionMultiplier = 0.70f;
		break;
	default:
		SurfaceFrictionMultiplier = 1.0f;
		break;
	}
}

void URajasthanVehiclePhysicsComponent::CalculateTireFrictionAndForces(float DeltaTime)
{
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (!Owner || !Owner->VehicleMesh)
	{
		return;
	}

	FVector Velocity = Owner->VehicleMesh->GetPhysicsLinearVelocity();
	float ForwardSpeed = FVector::DotProduct(Velocity, Owner->GetActorForwardVector());
	float LateralSpeed = FVector::DotProduct(Velocity, Owner->GetActorRightVector());

	// Calculate slip angle in degrees
	if (FMath::Abs(ForwardSpeed) > 100.0f) // > 3.6 km/h
	{
		LateralSlipAngle = FMath::RadiansToDegrees(FMath::Atan2(LateralSpeed, FMath::Abs(ForwardSpeed)));
	}
	else
	{
		LateralSlipAngle = 0.0f;
	}

	bIsDrifting = (FMath::Abs(LateralSlipAngle) > 14.0f) || bHandbrake;

	// Apply lateral counter-force based on tire friction
	float LateralFriction = 0.95f * SurfaceFrictionMultiplier;
	if (bIsDrifting)
	{
		LateralFriction *= 0.5f; // Reduced lateral grip while drifting
	}

	FVector LateralCounterForce = -Owner->GetActorRightVector() * LateralSpeed * LateralFriction * Owner->PerformanceSpecs.MassKg * 0.5f;
	Owner->VehicleMesh->AddForce(LateralCounterForce);

	// Apply handbrake rear lock
	if (bHandbrake)
	{
		Owner->VehicleMesh->AddForce(-Owner->GetActorForwardVector() * ForwardSpeed * 0.8f * Owner->PerformanceSpecs.MassKg);
	}
}
