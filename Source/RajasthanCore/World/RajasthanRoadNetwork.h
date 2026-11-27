// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "World/RajasthanWorldTypes.h"
#include "RajasthanRoadNetwork.generated.h"

/**
 * Graph-based Road Network Manager for Jaipur Open World
 * Provides A* / Dijkstra pathfinding for GPS routes and autonomous traffic
 */
UCLASS(BlueprintType)
class RAJASTHANCORE_API URajasthanRoadNetwork : public UObject
{
	GENERATED_BODY()

public:
	URajasthanRoadNetwork();

	/** Populates the Jaipur metropolitan road graph */
	void InitializeJaipurRoadGraph();

	/** Calculates shortest path route between two world coordinates */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|GPS")
	FRajasthanGPSRoute CalculateGPSRoute(const FVector& StartLocation, const FVector& EndLocation);

	/** Finds nearest road graph node to given location */
	UFUNCTION(BlueprintPure, Category = "Jaipur|GPS")
	int32 FindNearestNode(const FVector& Location) const;

	UFUNCTION(BlueprintPure, Category = "Jaipur|Roads")
	const TArray<FRajasthanRoadNode>& GetAllNodes() const { return Nodes; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roads")
	TArray<FRajasthanRoadNode> Nodes;

	void AddRoadNode(int32 ID, const FVector& Pos, const TArray<int32>& Connections, float SpeedLimit = 60.0f, bool bFlyover = false);
};
