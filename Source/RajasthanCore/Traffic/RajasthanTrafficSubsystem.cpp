// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficSubsystem.h"
#include "Traffic/RajasthanRoadNetworkManager.h"
#include "Traffic/RajasthanLaneManager.h"
#include "Traffic/RajasthanTrafficSignalManager.h"
#include "Traffic/RajasthanVehiclePoolManager.h"
#include "Traffic/RajasthanTrafficSpawnerComponent.h"
#include "Traffic/RajasthanTrafficDespawnerComponent.h"
#include "Traffic/RajasthanTrafficDensityManager.h"
#include "Traffic/RajasthanTrafficDebugManager.h"
#include "Traffic/RajasthanTrafficVehicle.h"
#include "Engine/World.h"

void URajasthanTrafficSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// 1. Initialize Road Network Graph
	RoadNetworkManager = NewObject<URajasthanRoadNetworkManager>(this, TEXT("RoadNetworkManager"));
	RoadNetworkManager->InitializeJaipurNetwork();

	// 2. Initialize Lane Manager
	LaneManager = NewObject<URajasthanLaneManager>(this, TEXT("LaneManager"));
	LaneManager->SetRoadNetwork(RoadNetworkManager);
	LaneManager->RegisterComponent();

	// 3. Initialize Traffic Signal Manager
	SignalManager = NewObject<URajasthanTrafficSignalManager>(this, TEXT("SignalManager"));
	SignalManager->SetRoadNetwork(RoadNetworkManager);
	SignalManager->RegisterComponent();

	// 4. Initialize Vehicle Pool Manager
	PoolManager = NewObject<URajasthanVehiclePoolManager>(this, TEXT("PoolManager"));
	PoolManager->RegisterComponent();
	PoolManager->InitializePool(35); // Default balanced mobile pool

	// 5. Initialize Density Manager
	DensityManager = NewObject<URajasthanTrafficDensityManager>(this, TEXT("DensityManager"));
	DensityManager->RegisterComponent();

	// 6. Initialize Spawner Component
	SpawnerComponent = NewObject<URajasthanTrafficSpawnerComponent>(this, TEXT("SpawnerComponent"));
	SpawnerComponent->Setup(RoadNetworkManager, PoolManager, DensityManager);
	SpawnerComponent->RegisterComponent();

	// 7. Initialize Despawner Component
	DespawnerComponent = NewObject<URajasthanTrafficDespawnerComponent>(this, TEXT("DespawnerComponent"));
	DespawnerComponent->Setup(PoolManager);
	DespawnerComponent->RegisterComponent();

	// 8. Initialize Debug Manager
	DebugManager = NewObject<URajasthanTrafficDebugManager>(this, TEXT("DebugManager"));
	DebugManager->Setup(RoadNetworkManager, PoolManager, DensityManager);
	DebugManager->RegisterComponent();

	UE_LOG(LogTemp, Log, TEXT("[RajasthanTrafficSubsystem] Phase 6 Advanced Traffic System initialized successfully. Lanes: %d, Intersections: %d"),
		RoadNetworkManager->GetAllLanes().Num(),
		RoadNetworkManager->GetAllIntersections().Num());
}

void URajasthanTrafficSubsystem::Deinitialize()
{
	if (SpawnerComponent)
	{
		SpawnerComponent->UnregisterComponent();
	}
	if (DespawnerComponent)
	{
		DespawnerComponent->UnregisterComponent();
	}
	if (DebugManager)
	{
		DebugManager->UnregisterComponent();
	}
	if (DensityManager)
	{
		DensityManager->UnregisterComponent();
	}
	if (PoolManager)
	{
		PoolManager->UnregisterComponent();
	}
	if (SignalManager)
	{
		SignalManager->UnregisterComponent();
	}
	if (LaneManager)
	{
		LaneManager->UnregisterComponent();
	}

	Super::Deinitialize();
}

void URajasthanTrafficSubsystem::SetTrafficDensity(ERajasthanTrafficDensityLevel DensityLevel)
{
	if (DensityManager)
	{
		DensityManager->SetDensityLevel(DensityLevel);
	}
}

void URajasthanTrafficSubsystem::TriggerEmergencyPreemption(int32 IntersectionID, int32 PrioritySegmentID, float DurationSec)
{
	if (SignalManager)
	{
		SignalManager->PreemptIntersectionForEmergency(IntersectionID, PrioritySegmentID, DurationSec);
	}
}

void URajasthanTrafficSubsystem::ClearEmergencyPreemption(int32 IntersectionID)
{
	if (SignalManager)
	{
		SignalManager->ClearEmergencyPreemption(IntersectionID);
	}
}

FRajasthanTrafficTelemetry URajasthanTrafficSubsystem::GetTrafficTelemetry() const
{
	if (DebugManager)
	{
		return DebugManager->GetCurrentTelemetry();
	}
	return FRajasthanTrafficTelemetry();
}

void URajasthanTrafficSubsystem::SetTrafficDebugVisuals(bool bEnable)
{
	if (DebugManager)
	{
		DebugManager->ToggleDebugOverlay(bEnable);
	}
}

void URajasthanTrafficSubsystem::SetMaxActiveVehicles(int32 MaxVehicles)
{
	if (DensityManager)
	{
		if (MaxVehicles <= 10)
		{
			DensityManager->SetDensityLevel(ERajasthanTrafficDensityLevel::VeryLow);
		}
		else if (MaxVehicles <= 20)
		{
			DensityManager->SetDensityLevel(ERajasthanTrafficDensityLevel::Low);
		}
		else if (MaxVehicles <= 35)
		{
			DensityManager->SetDensityLevel(ERajasthanTrafficDensityLevel::Medium);
		}
		else if (MaxVehicles <= 65)
		{
			DensityManager->SetDensityLevel(ERajasthanTrafficDensityLevel::High);
		}
		else
		{
			DensityManager->SetDensityLevel(ERajasthanTrafficDensityLevel::Ultra);
		}
	}
}

int32 URajasthanTrafficSubsystem::GetCurrentActiveVehicleCount() const
{
	return PoolManager ? PoolManager->GetActiveCount() : 0;
}

void URajasthanTrafficSubsystem::RegisterTrafficVehicle(AActor* VehicleActor)
{
	// Integrated with Phase 1 signature
}

void URajasthanTrafficSubsystem::UnregisterTrafficVehicle(AActor* VehicleActor)
{
	if (ARajasthanTrafficVehicle* TrafficVeh = Cast<ARajasthanTrafficVehicle>(VehicleActor))
	{
		if (PoolManager)
		{
			PoolManager->ReleaseVehicle(TrafficVeh);
		}
	}
}

void URajasthanTrafficSubsystem::CullDistantVehicles(const FVector& PlayerLocation, float DespawnRadius)
{
	if (DespawnerComponent)
	{
		DespawnerComponent->ProcessDespawningAndLODs(PlayerLocation, FVector::ForwardVector);
	}
}
