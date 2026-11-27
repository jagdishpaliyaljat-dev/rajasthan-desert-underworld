// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanVehiclePoolManager.h"
#include "Traffic/RajasthanTrafficVehicle.h"
#include "Traffic/RajasthanTrafficVehicleController.h"
#include "Engine/World.h"

URajasthanVehiclePoolManager::URajasthanVehiclePoolManager()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void URajasthanVehiclePoolManager::BeginPlay()
{
	Super::BeginPlay();
}

void URajasthanVehiclePoolManager::InitializePool(int32 InitialCapacity)
{
	DormantPool.Empty();
	ActiveVehicles.Empty();

	const int32 SafeCapacity = FMath::Clamp(InitialCapacity, 5, 120);

	// Distribute initial pool across the 10 vehicle types
	const TArray<ERajasthanTrafficVehicleType> Types = {
		ERajasthanTrafficVehicleType::Car,
		ERajasthanTrafficVehicleType::SUV,
		ERajasthanTrafficVehicleType::Motorcycle,
		ERajasthanTrafficVehicleType::Scooter,
		ERajasthanTrafficVehicleType::AutoRickshaw,
		ERajasthanTrafficVehicleType::Bus,
		ERajasthanTrafficVehicleType::Truck,
		ERajasthanTrafficVehicleType::Tractor,
		ERajasthanTrafficVehicleType::PoliceVehicle,
		ERajasthanTrafficVehicleType::Ambulance
	};

	for (int32 i = 0; i < SafeCapacity; ++i)
	{
		const ERajasthanTrafficVehicleType SelectedType = Types[i % Types.Num()];
		ARajasthanTrafficVehicle* Vehicle = SpawnPoolActor(SelectedType);
		if (Vehicle)
		{
			DormantPool.Add(Vehicle);
		}
	}
}

ARajasthanTrafficVehicle* URajasthanVehiclePoolManager::SpawnPoolActor(ERajasthanTrafficVehicleType Type)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Spawn far beneath world coordinates while dormant
	const FVector DormantLocation(0.0f, 0.0f, -50000.0f);
	ARajasthanTrafficVehicle* Vehicle = World->SpawnActor<ARajasthanTrafficVehicle>(ARajasthanTrafficVehicle::StaticClass(), DormantLocation, FRotator::ZeroRotator, SpawnParams);

	if (Vehicle)
	{
		Vehicle->VehicleSpecs = FRajasthanTrafficVehicleConfig::GetDefaultConfigForType(Type);
		Vehicle->ReturnToPool();

		// Spawn and attach AI Controller
		ARajasthanTrafficVehicleController* Controller = World->SpawnActor<ARajasthanTrafficVehicleController>(ARajasthanTrafficVehicleController::StaticClass());
		if (Controller)
		{
			Controller->Possess(Vehicle);
		}
	}

	return Vehicle;
}

ARajasthanTrafficVehicle* URajasthanVehiclePoolManager::AcquireVehicle(ERajasthanTrafficVehicleType DesiredType)
{
	// First search for exact type match in dormant pool
	for (int32 i = 0; i < DormantPool.Num(); ++i)
	{
		ARajasthanTrafficVehicle* Candidate = DormantPool[i];
		if (IsValid(Candidate) && Candidate->VehicleSpecs.VehicleType == DesiredType)
		{
			DormantPool.RemoveAt(i);
			ActiveVehicles.Add(Candidate);
			return Candidate;
		}
	}

	// Fallback to any dormant vehicle if exact type not in pool
	if (DormantPool.Num() > 0)
	{
		ARajasthanTrafficVehicle* Candidate = DormantPool.Pop();
		if (IsValid(Candidate))
		{
			Candidate->VehicleSpecs = FRajasthanTrafficVehicleConfig::GetDefaultConfigForType(DesiredType);
			ActiveVehicles.Add(Candidate);
			return Candidate;
		}
	}

	// Pool exhausted: dynamically expand by one if under maximum mobile threshold (75)
	if (ActiveVehicles.Num() < 75)
	{
		ARajasthanTrafficVehicle* NewVehicle = SpawnPoolActor(DesiredType);
		if (NewVehicle)
		{
			ActiveVehicles.Add(NewVehicle);
			return NewVehicle;
		}
	}

	return nullptr;
}

void URajasthanVehiclePoolManager::ReleaseVehicle(ARajasthanTrafficVehicle* Vehicle)
{
	if (!Vehicle)
	{
		return;
	}

	ActiveVehicles.Remove(Vehicle);

	if (IsValid(Vehicle))
	{
		Vehicle->ReturnToPool();
		// Place back far below ground
		Vehicle->SetActorLocation(FVector(0.0f, 0.0f, -50000.0f));
		if (!DormantPool.Contains(Vehicle))
		{
			DormantPool.Add(Vehicle);
		}
	}
}
