// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanLaneManager.generated.h"

class AActor;
class URajasthanRoadNetworkManager;

/**
 * Lane Manager Component handling multi-lane tracking, safe lane change gaps, and Indian traffic overtaking rules
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanLaneManager : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanLaneManager();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Links the road network reference */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Lanes")
	void SetRoadNetwork(URajasthanRoadNetworkManager* InRoadNetwork);

	/** Registers vehicle presence in a specific lane */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Lanes")
	void RegisterVehicleInLane(AActor* Vehicle, int32 LaneID, float DistanceAlongLane);

	/** Removes vehicle from lane tracking */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Lanes")
	void UnregisterVehicleFromLane(AActor* Vehicle, int32 LaneID);

	/** Finds the leader (vehicle directly ahead in the same lane) */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Lanes")
	bool FindLeadingVehicleInLane(int32 LaneID, float CurrentDistanceAlongLane, AActor*& OutLeaderActor, float& OutDistanceGapMeters) const;

	/** Checks whether changing to target adjacent lane is safe (gap acceptance) */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Lanes")
	bool CanSafelyChangeLane(AActor* SelfVehicle, int32 CurrentLaneID, bool bChangeToRight, int32& OutTargetLaneID) const;

	/** Returns lateral lane offset in centimeters for lane changing interpolation */
	UFUNCTION(BlueprintPure, Category = "Traffic|Lanes")
	static float CalculateLaneChangeLateralOffset(float AlphaProgress, float LaneWidth = 350.0f);

protected:
	UPROPERTY(Transient)
	TObjectPtr<URajasthanRoadNetworkManager> RoadNetwork;

	/** Mapping of LaneID to array of vehicles and their distance along the lane */
	struct FLaneVehicleEntry
	{
		TWeakObjectPtr<AActor> Vehicle;
		float DistanceAlongLaneMeters;
	};

	TMap<int32, TArray<FLaneVehicleEntry>> LaneOccupancyMap;
};
