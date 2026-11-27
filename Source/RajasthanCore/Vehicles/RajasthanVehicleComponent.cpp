// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleComponent.h"
#include "GameFramework/Pawn.h"

URajasthanVehicleComponent::URajasthanVehicleComponent()
	: VehicleType(ERajasthanVehicleType::SUV)
	, MaxSpeedKmph(160.0f)
	, MaxHealth(1000.0f)
	, CurrentHealth(1000.0f)
	, CurrentDriver(nullptr)
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool URajasthanVehicleComponent::RequestEnter(APawn* InPawn)
{
	if (!InPawn || HasDriver())
	{
		return false;
	}

	CurrentDriver = InPawn;
	OnDriverChanged.Broadcast(CurrentDriver);
	UE_LOG(LogTemp, Log, TEXT("Vehicle entered by %s"), *InPawn->GetName());
	return true;
}

bool URajasthanVehicleComponent::RequestExit(APawn* InPawn)
{
	if (CurrentDriver != InPawn)
	{
		return false;
	}

	CurrentDriver = nullptr;
	OnDriverChanged.Broadcast(nullptr);
	UE_LOG(LogTemp, Log, TEXT("Vehicle exited by %s"), *InPawn->GetName());
	return true;
}
