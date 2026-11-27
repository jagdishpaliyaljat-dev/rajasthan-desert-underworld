// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficDebugManager.h"
#include "Traffic/RajasthanRoadNetworkManager.h"
#include "Traffic/RajasthanVehiclePoolManager.h"
#include "Traffic/RajasthanTrafficDensityManager.h"
#include "Traffic/RajasthanTrafficVehicle.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

URajasthanTrafficDebugManager::URajasthanTrafficDebugManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f; // 10Hz debug refresh
}

void URajasthanTrafficDebugManager::BeginPlay()
{
	Super::BeginPlay();
}

void URajasthanTrafficDebugManager::Setup(URajasthanRoadNetworkManager* InRoadNetwork, URajasthanVehiclePoolManager* InPoolManager, URajasthanTrafficDensityManager* InDensityManager)
{
	RoadNetwork = InRoadNetwork;
	PoolManager = InPoolManager;
	DensityManager = InDensityManager;
}

void URajasthanTrafficDebugManager::ToggleDebugOverlay(bool bEnable)
{
	bShowRoadNetworkLines = bEnable;
	bShowSensorRaycasts = bEnable;
	bShowVehicleAIStateText = bEnable;
}

void URajasthanTrafficDebugManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateTelemetryData(DeltaTime);

#if WITH_EDITOR || !(UE_BUILD_SHIPPING)
	if (bShowRoadNetworkLines || bShowSensorRaycasts || bShowVehicleAIStateText)
	{
		DrawDebugVisuals();
	}
#endif
}

void URajasthanTrafficDebugManager::UpdateTelemetryData(float DeltaTime)
{
	if (!PoolManager)
	{
		return;
	}

	CachedTelemetry.TotalActiveVehicles = PoolManager->GetActiveCount();
	CachedTelemetry.TotalPooledVehicles = PoolManager->GetDormantCount();
	CachedTelemetry.CurrentSimulationFPS = (DeltaTime > 0.0f) ? (1.0f / DeltaTime) : 60.0f;

	if (DensityManager)
	{
		CachedTelemetry.CurrentDensityLevel = DensityManager->GetDensityLevel();
	}

	int32 Lod0 = 0;
	int32 Lod1 = 0;
	int32 Lod2 = 0;

	for (ARajasthanTrafficVehicle* Vehicle : PoolManager->GetActiveVehicles())
	{
		if (IsValid(Vehicle))
		{
			switch (Vehicle->CurrentLODTier)
			{
			case ERajasthanTrafficLODTier::NearFullPhysics: Lod0++; break;
			case ERajasthanTrafficLODTier::MidKinematic: Lod1++; break;
			case ERajasthanTrafficLODTier::FarTopological: Lod2++; break;
			default: break;
			}
		}
	}

	CachedTelemetry.VehiclesLOD0_FullPhysics = Lod0;
	CachedTelemetry.VehiclesLOD1_Kinematic = Lod1;
	CachedTelemetry.VehiclesLOD2_Topological = Lod2;
	// Sensor raycasts count: 3 rays for each LOD 0 vehicle + 1 for each LOD 1 vehicle
	CachedTelemetry.TotalSensorRaycastsThisFrame = (Lod0 * 3) + (Lod1 * 1);
	// Approx microseconds per frame on mobile ARM: ~12 us per LOD0 vehicle, ~4 us per LOD1, ~1 us per LOD2
	CachedTelemetry.AverageTickTimeMicroseconds = float((Lod0 * 12) + (Lod1 * 4) + (Lod2 * 1));
}

void URajasthanTrafficDebugManager::DrawDebugVisuals()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// 1. Draw Road Network Lane Lines
	if (bShowRoadNetworkLines && RoadNetwork)
	{
		for (const auto& Pair : RoadNetwork->GetAllLanes())
		{
			const FRajasthanLaneData& Lane = Pair.Value;
			const FColor LaneColor = Lane.bIsForwardDirection ? FColor::Green : FColor::Cyan;

			for (int32 i = 0; i < Lane.CenterlineWaypoints.Num() - 1; ++i)
			{
				DrawDebugLine(World, Lane.CenterlineWaypoints[i], Lane.CenterlineWaypoints[i + 1], LaneColor, false, 0.15f, 0, 8.0f);
			}
		}
	}

	// 2. Draw Vehicle State Text & Raycasts
	if (PoolManager)
	{
		for (ARajasthanTrafficVehicle* Vehicle : PoolManager->GetActiveVehicles())
		{
			if (!IsValid(Vehicle))
			{
				continue;
			}

			const FVector Loc = Vehicle->GetActorLocation();

			if (bShowVehicleAIStateText)
			{
				const FString StateStr = FString::Printf(TEXT("[%s] %s | %.0f km/h"),
					*UEnum::GetValueAsString(Vehicle->VehicleSpecs.VehicleType),
					*UEnum::GetValueAsString(Vehicle->CurrentAIState),
					Vehicle->CurrentSpeedKmph);

				DrawDebugString(World, Loc + FVector(0.0f, 0.0f, 120.0f), StateStr, nullptr, FColor::Yellow, 0.15f, true, 1.1f);
			}

			if (bShowSensorRaycasts && Vehicle->CurrentLODTier == ERajasthanTrafficLODTier::NearFullPhysics)
			{
				const FVector Fwd = Vehicle->GetActorForwardVector();
				const FVector SensorOrigin = Loc + FVector(0.0f, 0.0f, 40.0f);
				DrawDebugLine(World, SensorOrigin, SensorOrigin + (Fwd * 1500.0f), FColor::Orange, false, 0.15f, 0, 4.0f);
			}
		}
	}
}
