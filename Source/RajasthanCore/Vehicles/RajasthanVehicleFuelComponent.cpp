// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleFuelComponent.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "Vehicles/RajasthanVehicleEngineComponent.h"

URajasthanVehicleFuelComponent::URajasthanVehicleFuelComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	CurrentFuelLiters = FuelCapacityLiters;
}

void URajasthanVehicleFuelComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	ConsumeFuel(DeltaTime);
}

void URajasthanVehicleFuelComponent::ConsumeFuel(float DeltaTime)
{
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (!Owner || !Owner->EngineComponent || !Owner->EngineComponent->IsEngineRunning())
	{
		return;
	}

	float Speed = Owner->GetCurrentSpeedKmph();
	// Consumption rate scaled by speed and idle baseline
	float KmTraveled = (Speed * DeltaTime) / 3600.0f;
	float Consumed = (KmTraveled * (LitersPer100Km / 100.0f)) + (0.0001f * DeltaTime); // Idle burn

	CurrentFuelLiters = FMath::Clamp(CurrentFuelLiters - Consumed, 0.0f, FuelCapacityLiters);
	OnFuelChanged.Broadcast(CurrentFuelLiters, FuelCapacityLiters);

	if (CurrentFuelLiters <= 0.0f)
	{
		OnFuelEmpty.Broadcast();
		Owner->EngineComponent->StopEngine();
	}
}

float URajasthanVehicleFuelComponent::Refuel(float Liters)
{
	float Old = CurrentFuelLiters;
	CurrentFuelLiters = FMath::Clamp(CurrentFuelLiters + Liters, 0.0f, FuelCapacityLiters);
	OnFuelChanged.Broadcast(CurrentFuelLiters, FuelCapacityLiters);
	return CurrentFuelLiters - Old;
}
