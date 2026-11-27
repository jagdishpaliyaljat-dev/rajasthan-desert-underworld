// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "World/RajasthanWorldTypes.h"
#include "RajasthanRoadNetworkManager.generated.h"

/**
 * Advanced Connected Jaipur Road Network Manager for Phase 6 Traffic AI
 * Supports multi-lane segments, roundabouts, market alleys, flyovers, highways, and intersection navigation.
 */
UCLASS(BlueprintType)
class RAJASTHANCORE_API URajasthanRoadNetworkManager : public UObject
{
	GENERATED_BODY()

public:
	URajasthanRoadNetworkManager();

	/** Initializes the comprehensive Jaipur road graph with nodes, multi-lane segments, and intersections */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|Traffic|Roads")
	void InitializeJaipurNetwork();

	/** Finds the closest lane and waypoint index to a given world position */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Traffic|Roads")
	bool FindNearestLane(const FVector& WorldPos, int32& OutLaneID, int32& OutNearestWaypointIndex, float& OutDistSq) const;

	/** Gets centerline waypoint position for a specific lane */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Traffic|Roads")
	bool GetLaneWaypoint(int32 LaneID, int32 WaypointIndex, FVector& OutLocation) const;

	/** Gets total number of waypoints in a lane */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Traffic|Roads")
	int32 GetLaneWaypointCount(int32 LaneID) const;

	/** Retrieves lane information struct by ID */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Traffic|Roads")
	bool GetLaneData(int32 LaneID, FRajasthanLaneData& OutLaneData) const;

	/** Retrieves road segment by ID */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Traffic|Roads")
	bool GetSegmentData(int32 SegmentID, FRajasthanRoadSegment& OutSegment) const;

	/** Gets all intersection data for traffic signals */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Traffic|Roads")
	const TArray<FRajasthanIntersectionData>& GetAllIntersections() const { return Intersections; }

	/** Retrieves a specific intersection by ID */
	FRajasthanIntersectionData* GetIntersectionMutable(int32 IntersectionID);

	/** Finds the next connecting lane when a vehicle reaches the end of its current lane */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|Traffic|Roads")
	int32 GetNextConnectingLane(int32 CurrentLaneID, bool bPreferLeftTurn = false, bool bPreferRightTurn = false) const;

	/** Returns a random valid spawn lane and location based on district type */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|Traffic|Roads")
	bool GetRandomSpawnLocation(EJaipurDistrict District, FVector& OutLocation, FRotator& OutRotation, int32& OutLaneID) const;

	/** Checks if a coordinate is inside an intersection clearance box */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Traffic|Roads")
	int32 FindEnclosingIntersection(const FVector& WorldLocation) const;

	/** Returns all registered segments */
	const TArray<FRajasthanRoadSegment>& GetAllSegments() const { return Segments; }

	/** Returns all registered lanes */
	const TMap<int32, FRajasthanLaneData>& GetAllLanes() const { return Lanes; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roads")
	TArray<FRajasthanRoadNode> Nodes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roads")
	TArray<FRajasthanRoadSegment> Segments;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roads")
	TMap<int32, FRajasthanLaneData> Lanes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roads")
	TArray<FRajasthanIntersectionData> Intersections;

	/** Helper to construct bidirectional or one-way multi-lane segments */
	void BuildRoadSegment(int32 SegmentID, int32 StartNode, int32 EndNode, ERajasthanRoadType RoadType, int32 ForwardLanes, int32 BackwardLanes, float SpeedLimit, bool bOneWay = false);

	/** Helper to construct a traffic signal intersection */
	void BuildIntersection(int32 InterID, const FName& Name, const FVector& Center, float Radius, const TArray<int32>& InSegments, const TArray<int32>& OutSegments);
};
