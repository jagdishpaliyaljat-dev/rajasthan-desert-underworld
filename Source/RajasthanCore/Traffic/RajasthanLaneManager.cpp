// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanLaneManager.h"
#include "Traffic/RajasthanRoadNetworkManager.h"
#include "GameFramework/Actor.h"

URajasthanLaneManager::URajasthanLaneManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f; // 10Hz tick is optimal for lane tracking on mobile
}

void URajasthanLaneManager::BeginPlay()
{
	Super::BeginPlay();
}

void URajasthanLaneManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Cleanup invalid/destroyed actors from occupancy map
	for (auto& Pair : LaneOccupancyMap)
	{
		Pair.Value.RemoveAll([](const FLaneVehicleEntry& Entry) {
			return !Entry.Vehicle.IsValid();
		});
	}
}

void URajasthanLaneManager::SetRoadNetwork(URajasthanRoadNetworkManager* InRoadNetwork)
{
	RoadNetwork = InRoadNetwork;
}

void URajasthanLaneManager::RegisterVehicleInLane(AActor* Vehicle, int32 LaneID, float DistanceAlongLane)
{
	if (!Vehicle)
	{
		return;
	}

	TArray<FLaneVehicleEntry>& Entries = LaneOccupancyMap.FindOrAdd(LaneID);
	for (FLaneVehicleEntry& Entry : Entries)
	{
		if (Entry.Vehicle.Get() == Vehicle)
		{
			Entry.DistanceAlongLaneMeters = DistanceAlongLane;
			return;
		}
	}

	FLaneVehicleEntry NewEntry;
	NewEntry.Vehicle = Vehicle;
	NewEntry.DistanceAlongLaneMeters = DistanceAlongLane;
	Entries.Add(NewEntry);
}

void URajasthanLaneManager::UnregisterVehicleFromLane(AActor* Vehicle, int32 LaneID)
{
	if (!Vehicle)
	{
		return;
	}

	if (TArray<FLaneVehicleEntry>* Entries = LaneOccupancyMap.Find(LaneID))
	{
		Entries->RemoveAll([Vehicle](const FLaneVehicleEntry& Entry) {
			return Entry.Vehicle.Get() == Vehicle;
		});
	}
}

bool URajasthanLaneManager::FindLeadingVehicleInLane(int32 LaneID, float CurrentDistanceAlongLane, AActor*& OutLeaderActor, float& OutDistanceGapMeters) const
{
	OutLeaderActor = nullptr;
	OutDistanceGapMeters = TNumericLimits<float>::Max();

	const TArray<FLaneVehicleEntry>* Entries = LaneOccupancyMap.Find(LaneID);
	if (!Entries || Entries->Num() == 0)
	{
		return false;
	}

	for (const FLaneVehicleEntry& Entry : *Entries)
	{
		if (!Entry.Vehicle.IsValid())
		{
			continue;
		}

		const float Delta = Entry.DistanceAlongLaneMeters - CurrentDistanceAlongLane;
		// Must be in front (Delta > 0.5m) and closer than current minimum gap
		if (Delta > 0.5f && Delta < OutDistanceGapMeters)
		{
			OutDistanceGapMeters = Delta;
			OutLeaderActor = Entry.Vehicle.Get();
		}
	}

	return OutLeaderActor != nullptr;
}

bool URajasthanLaneManager::CanSafelyChangeLane(AActor* SelfVehicle, int32 CurrentLaneID, bool bChangeToRight, int32& OutTargetLaneID) const
{
	OutTargetLaneID = INDEX_NONE;

	if (!RoadNetwork || !SelfVehicle)
	{
		return false;
	}

	FRajasthanLaneData CurrentLane;
	if (!RoadNetwork->GetLaneData(CurrentLaneID, CurrentLane))
	{
		return false;
	}

	const int32 CandidateLaneID = bChangeToRight ? CurrentLane.RightNeighborLaneID : CurrentLane.LeftNeighborLaneID;
	if (CandidateLaneID == INDEX_NONE)
	{
		return false;
	}

	// Gap acceptance check on target lane
	const TArray<FLaneVehicleEntry>* TargetEntries = LaneOccupancyMap.Find(CandidateLaneID);
	if (!TargetEntries || TargetEntries->Num() == 0)
	{
		// Target lane is empty, completely safe
		OutTargetLaneID = CandidateLaneID;
		return true;
	}

	const FVector SelfLoc = SelfVehicle->GetActorLocation();
	const float SafeFrontGapSq = FMath::Square(1500.0f); // 15 meters front buffer
	const float SafeRearGapSq = FMath::Square(1200.0f);  // 12 meters rear buffer

	for (const FLaneVehicleEntry& Entry : *TargetEntries)
	{
		if (AActor* Other = Entry.Vehicle.Get())
		{
			const float DistSq = FVector::DistSquared(SelfLoc, Other->GetActorLocation());
			// If any vehicle in target lane is within safe bubble, lane change is unsafe
			if (DistSq < SafeRearGapSq)
			{
				return false;
			}
		}
	}

	OutTargetLaneID = CandidateLaneID;
	return true;
}

float URajasthanLaneManager::CalculateLaneChangeLateralOffset(float AlphaProgress, float LaneWidth)
{
	// Smooth S-curve (cubic Hermite) transition across lanes
	const float ClampedAlpha = FMath::Clamp(AlphaProgress, 0.0f, 1.0f);
	const float SmoothStep = ClampedAlpha * ClampedAlpha * (3.0f - 2.0f * ClampedAlpha);
	return SmoothStep * LaneWidth;
}
