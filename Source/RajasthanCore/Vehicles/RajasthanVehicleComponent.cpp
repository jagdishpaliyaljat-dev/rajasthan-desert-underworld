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

FText URajasthanVehicleComponent::GetInteractionPrompt_Implementation(APawn* Interactor)
{
	switch (VehicleType)
	{
	case ERajasthanVehicleType::Sedan:
		return FText::FromString(TEXT("Drive Taxi / Sedan"));
	case ERajasthanVehicleType::SUV:
		return FText::FromString(TEXT("Drive Thar SUV"));
	case ERajasthanVehicleType::Truck:
		return FText::FromString(TEXT("Drive Highway Truck"));
	case ERajasthanVehicleType::AutoRickshaw:
		return FText::FromString(TEXT("Drive Auto Rickshaw"));
	case ERajasthanVehicleType::Motorcycle:
		return FText::FromString(TEXT("Ride Bullet"));
	default:
		return FText::FromString(TEXT("Enter Vehicle"));
	}
}

bool URajasthanVehicleComponent::CanInteract_Implementation(APawn* Interactor)
{
	return !HasDriver() && (Interactor != nullptr);
}

bool URajasthanVehicleComponent::PerformInteraction_Implementation(APawn* Interactor)
{
	return RequestEnter(Interactor);
}
