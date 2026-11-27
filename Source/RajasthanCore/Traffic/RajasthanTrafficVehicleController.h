// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficVehicleController.generated.h"

class ARajasthanTrafficVehicle;
class URajasthanRoadNetworkManager;
class URajasthanLaneManager;
class URajasthanTrafficSignalManager;

/**
 * Intelligent Traffic AI Controller
 * Implements Pure Pursuit steering, Intelligent Driver Model (IDM) following,
 * Indian traffic lane discipline, traffic light queuing, obstacle avoidance, stuck recovery, and emergency siren yielding.
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanTrafficVehicleController : public AAIController
{
	GENERATED_BODY()

public:
	ARajasthanTrafficVehicleController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaTime) override;

	/** Links core system managers */
	void SetTrafficManagers(URajasthanRoadNetworkManager* InRoadNetwork, URajasthanLaneManager* InLaneManager, URajasthanTrafficSignalManager* InSignalManager);

	/** Force state transition */
	UFUNCTION(BlueprintCallable, Category = "Traffic|AI")
	void SetAIState(ERajasthanTrafficAIState NewState);

protected:
	UPROPERTY(Transient)
	TObjectPtr<ARajasthanTrafficVehicle> TrafficVehicle;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanRoadNetworkManager> RoadNetwork;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanLaneManager> LaneManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficSignalManager> SignalManager;

	/** Behavioral Timers */
	float StuckTimer = 0.0f;
	float StuckRecoveryTimer = 0.0f;
	float LaneChangeProgress = 0.0f;
	int32 LaneChangeTargetLaneID = INDEX_NONE;
	float SlowLeaderFollowTimer = 0.0f;

	/** AI Decision Pipeline Methods */
	void ProcessEmergencySirenYield();
	void ProcessTrafficSignals(float& OutThrottle, float& OutBrake);
	void ProcessObstacleAvoidance(float& OutThrottle, float& OutBrake, float& OutSteering);
	void ProcessLaneFollowing(float DeltaTime, float& OutThrottle, float& OutBrake, float& OutSteering);
	void ProcessStuckRecovery(float DeltaTime, float& OutThrottle, float& OutBrake, float& OutSteering);
	void EvaluateOvertakingOpportunity(float DeltaTime);
};
