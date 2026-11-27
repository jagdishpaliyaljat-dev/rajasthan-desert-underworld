// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleEngineComponent.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "Vehicles/RajasthanVehicleFuelComponent.h"
#include "Components/SkeletalMeshComponent.h"

URajasthanVehicleEngineComponent::URajasthanVehicleEngineComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	// Standard 5-speed gear ratios
	GearRatios = { 3.8f, 2.3f, 1.5f, 1.0f, 0.78f };
}

void URajasthanVehicleEngineComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEngineRunning)
	{
		UpdateRPMAndShifting(DeltaTime);
		ApplyDriveForces(DeltaTime);
	}
	else
	{
		CurrentRPM = FMath::FInterpTo(CurrentRPM, 0.0f, DeltaTime, 4.0f);
	}
}

void URajasthanVehicleEngineComponent::SetThrottleInput(float Value)
{
	CurrentThrottle = Value;
}

void URajasthanVehicleEngineComponent::StartEngine()
{
	bEngineRunning = true;
	CurrentRPM = 800.0f;
}

void URajasthanVehicleEngineComponent::StopEngine()
{
	bEngineRunning = false;
}

void URajasthanVehicleEngineComponent::ShiftGearUp()
{
	int8 Next = static_cast<int8>(CurrentGear) + 1;
	if (Next <= 5)
	{
		CurrentGear = static_cast<ERajasthanGear>(Next);
		CurrentRPM = FMath::Max(CurrentRPM * 0.65f, 1200.0f);
	}
}

void URajasthanVehicleEngineComponent::ShiftGearDown()
{
	int8 Prev = static_cast<int8>(CurrentGear) - 1;
	if (Prev >= -1)
	{
		CurrentGear = static_cast<ERajasthanGear>(Prev);
		CurrentRPM = FMath::Min(CurrentRPM * 1.35f, 6000.0f);
	}
}

void URajasthanVehicleEngineComponent::UpdateRPMAndShifting(float DeltaTime)
{
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (!Owner) return;

	// Check fuel
	if (Owner->FuelComponent && Owner->FuelComponent->IsTankEmpty())
	{
		StopEngine();
		return;
	}

	float Speed = Owner->GetCurrentSpeedKmph();

	if (CurrentThrottle < 0.0f && Speed < 5.0f)
	{
		CurrentGear = ERajasthanGear::Reverse;
	}
	else if (CurrentThrottle > 0.0f && CurrentGear == ERajasthanGear::Reverse && Speed < 5.0f)
	{
		CurrentGear = ERajasthanGear::First;
	}

	// Automatic transmission shift logic
	if (TransmissionType == ERajasthanTransmissionType::Automatic && CurrentGear != ERajasthanGear::Reverse)
	{
		if (Speed < 25.0f) CurrentGear = ERajasthanGear::First;
		else if (Speed < 55.0f) CurrentGear = ERajasthanGear::Second;
		else if (Speed < 90.0f) CurrentGear = ERajasthanGear::Third;
		else if (Speed < 130.0f) CurrentGear = ERajasthanGear::Fourth;
		else CurrentGear = ERajasthanGear::Fifth;
	}

	// Dynamic RPM calculation
	float TargetRPM = 800.0f;
	if (FMath::Abs(CurrentThrottle) > 0.05f)
	{
		int32 GearIdx = FMath::Clamp(static_cast<int32>(CurrentGear) - 1, 0, GearRatios.Num() - 1);
		float Ratio = GearRatios[GearIdx];
		TargetRPM = 800.0f + (Speed * Ratio * 45.0f) + (FMath::Abs(CurrentThrottle) * 1200.0f);
	}
	CurrentRPM = FMath::FInterpTo(CurrentRPM, FMath::Clamp(TargetRPM, 800.0f, 6500.0f), DeltaTime, 8.0f);
}

void URajasthanVehicleEngineComponent::ApplyDriveForces(float DeltaTime)
{
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (!Owner || !Owner->VehicleMesh || FMath::IsNearlyZero(CurrentThrottle))
	{
		return;
	}

	float Speed = Owner->GetCurrentSpeedKmph();
	if (Speed >= Owner->PerformanceSpecs.MaxSpeedKmph && CurrentThrottle > 0.0f)
	{
		return; // Reached top speed limiter
	}

	float Direction = (CurrentGear == ERajasthanGear::Reverse) ? -1.0f : 1.0f;
	float DriveForceMagnitude = Owner->PerformanceSpecs.PeakTorqueNm * 45.0f * CurrentThrottle * Direction;

	FVector DriveForce = Owner->GetActorForwardVector() * DriveForceMagnitude;
	Owner->VehicleMesh->AddForce(DriveForce);
}
