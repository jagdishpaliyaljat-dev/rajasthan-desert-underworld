// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficSignalManager.generated.h"

class URajasthanRoadNetworkManager;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnSignalStateChanged, int32, IntersectionID, int32, PhaseIndex, ERajasthanSignalColor, NewColor);

/**
 * Traffic Signal Controller managing Jaipur intersections, phase timing, stop lines, and emergency preemption
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanTrafficSignalManager : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanTrafficSignalManager();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Links Road Network Manager */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Signals")
	void SetRoadNetwork(URajasthanRoadNetworkManager* InRoadNetwork);

	/** Queries whether a vehicle on a specific lane has right of way into the intersection */
	UFUNCTION(BlueprintPure, Category = "Traffic|Signals")
	ERajasthanSignalColor GetSignalColorForLane(int32 LaneID, int32 IntersectionID) const;

	/** Gets stop line world location for a lane approaching an intersection */
	UFUNCTION(BlueprintPure, Category = "Traffic|Signals")
	bool GetStopLineForLane(int32 LaneID, int32 IntersectionID, FVector& OutStopLineLocation) const;

	/** Preempts intersection signals for approaching emergency vehicle */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Signals")
	void PreemptIntersectionForEmergency(int32 IntersectionID, int32 PriorityIncomingSegmentID, float PreemptDurationSec = 15.0f);

	/** Restores normal traffic signal cycles after emergency vehicle passes */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Signals")
	void ClearEmergencyPreemption(int32 IntersectionID);

	/** Broadcasts signal state changes */
	UPROPERTY(BlueprintAssignable, Category = "Traffic|Signals")
	FOnSignalStateChanged OnSignalStateChanged;

protected:
	UPROPERTY(Transient)
	TObjectPtr<URajasthanRoadNetworkManager> RoadNetwork;

	/** Internal state tracking for each intersection */
	struct FIntersectionRuntimeState
	{
		int32 CurrentPhase = 0;
		float ElapsedTime = 0.0f;
		ERajasthanSignalColor PhaseColor = ERajasthanSignalColor::Green;
		bool bPreempted = false;
		float PreemptTimer = 0.0f;
		int32 PreemptPrioritySegment = INDEX_NONE;
	};

	TMap<int32, FIntersectionRuntimeState> IntersectionStates;

	void UpdateIntersectionCycle(int32 IntersectionID, FRajasthanIntersectionData& Data, FIntersectionRuntimeState& State, float DeltaTime);
};
