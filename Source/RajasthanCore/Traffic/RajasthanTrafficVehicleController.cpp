// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficVehicleController.h"
#include "Traffic/RajasthanTrafficVehicle.h"
#include "Traffic/RajasthanRoadNetworkManager.h"
#include "Traffic/RajasthanLaneManager.h"
#include "Traffic/RajasthanTrafficSignalManager.h"
#include "Traffic/RajasthanTrafficRulesComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

ARajasthanTrafficVehicleController::ARajasthanTrafficVehicleController()
{
	PrimaryActorTick.bCanEverTick = true;
	bWantsPlayerState = false;
}

void ARajasthanTrafficVehicleController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	TrafficVehicle = Cast<ARajasthanTrafficVehicle>(InPawn);
}

void ARajasthanTrafficVehicleController::SetTrafficManagers(URajasthanRoadNetworkManager* InRoadNetwork, URajasthanLaneManager* InLaneManager, URajasthanTrafficSignalManager* InSignalManager)
{
	RoadNetwork = InRoadNetwork;
	LaneManager = InLaneManager;
	SignalManager = InSignalManager;
}

void ARajasthanTrafficVehicleController::SetAIState(ERajasthanTrafficAIState NewState)
{
	if (TrafficVehicle)
	{
		TrafficVehicle->CurrentAIState = NewState;
	}
}

void ARajasthanTrafficVehicleController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!TrafficVehicle || TrafficVehicle->CurrentAIState == ERajasthanTrafficAIState::InactiveInPool)
	{
		return;
	}

	float Throttle = 0.0f;
	float Brake = 0.0f;
	float Steering = 0.0f;

	// Check if recovering from stuck
	if (TrafficVehicle->CurrentAIState == ERajasthanTrafficAIState::RecoveringStuck)
	{
		ProcessStuckRecovery(DeltaTime, Throttle, Brake, Steering);
		TrafficVehicle->SetDrivingInputs(Throttle, Brake, Steering);
		return;
	}

	// 1. Process Emergency Siren Reaction
	ProcessEmergencySirenYield();

	// 2. Process Lane Following (Pure Pursuit)
	ProcessLaneFollowing(DeltaTime, Throttle, Brake, Steering);

	// 3. Process Obstacle and Preceding Vehicle Detection
	ProcessObstacleAvoidance(Throttle, Brake, Steering);

	// 4. Process Traffic Light Signals
	ProcessTrafficSignals(Throttle, Brake);

	// 5. Evaluate Overtaking Opportunity on Multi-Lane Roads
	EvaluateOvertakingOpportunity(DeltaTime);

	// 6. Stuck Detection
	if (TrafficVehicle->CurrentSpeedKmph < 1.0f &&
		TrafficVehicle->CurrentAIState != ERajasthanTrafficAIState::StoppingAtSignal &&
		TrafficVehicle->CurrentAIState != ERajasthanTrafficAIState::WaitingAtIntersection)
	{
		StuckTimer += DeltaTime;
		if (StuckTimer > 4.5f)
		{
			SetAIState(ERajasthanTrafficAIState::RecoveringStuck);
			StuckRecoveryTimer = 1.8f;
			StuckTimer = 0.0f;
		}
	}
	else
	{
		StuckTimer = 0.0f;
	}

	TrafficVehicle->SetDrivingInputs(Throttle, Brake, Steering);
}

void ARajasthanTrafficVehicleController::ProcessEmergencySirenYield()
{
	if (!TrafficVehicle || TrafficVehicle->VehicleSpecs.bIsEmergencyVehicle)
	{
		return;
	}

	// In India, traffic pulls to the left side of the road to yield to emergency vehicles
	if (TrafficVehicle->CurrentAIState == ERajasthanTrafficAIState::YieldingToEmergency)
	{
		// Maintain yield state until siren is distant
		return;
	}
}

void ARajasthanTrafficVehicleController::ProcessTrafficSignals(float& OutThrottle, float& OutBrake)
{
	if (!TrafficVehicle || !RoadNetwork || !SignalManager)
	{
		return;
	}

	const int32 EnclosingInterID = RoadNetwork->FindEnclosingIntersection(TrafficVehicle->GetActorLocation());
	if (EnclosingInterID == INDEX_NONE)
	{
		return;
	}

	const ERajasthanSignalColor SignalColor = SignalManager->GetSignalColorForLane(TrafficVehicle->CurrentLaneID, EnclosingInterID);
	if (SignalColor == ERajasthanSignalColor::Green)
	{
		if (TrafficVehicle->CurrentAIState == ERajasthanTrafficAIState::StoppingAtSignal)
		{
			SetAIState(ERajasthanTrafficAIState::Cruising);
		}
		return;
	}

	FVector StopLinePos;
	if (SignalManager->GetStopLineForLane(TrafficVehicle->CurrentLaneID, EnclosingInterID, StopLinePos))
	{
		const float DistToStopLine = FVector::Dist(TrafficVehicle->GetActorLocation(), StopLinePos) * 0.01f;

		if (SignalColor == ERajasthanSignalColor::Yellow)
		{
			if (TrafficVehicle->RulesComponent && !TrafficVehicle->RulesComponent->ShouldStopForYellowSignal(DistToStopLine, TrafficVehicle->CurrentSpeedKmph, 3.0f))
			{
				return; // Dilemma zone decision: punch through
			}
		}

		// Decelerate toward stop line
		if (DistToStopLine < 35.0f) // Within 35 meters of stop line
		{
			SetAIState(ERajasthanTrafficAIState::StoppingAtSignal);
			OutThrottle = 0.0f;
			if (DistToStopLine > 3.0f)
			{
				OutBrake = FMath::Clamp(1.0f - (DistToStopLine / 35.0f), 0.3f, 0.9f);
			}
			else
			{
				OutBrake = 1.0f;
			}
		}
	}
}

void ARajasthanTrafficVehicleController::ProcessObstacleAvoidance(float& OutThrottle, float& OutBrake, float& OutSteering)
{
	if (!TrafficVehicle)
	{
		return;
	}

	float HitDistMeters = 100.0f;
	AActor* HitActor = nullptr;
	bool bLeftHit = false;
	bool bRightHit = false;

	if (TrafficVehicle->PerformForwardSensorTraces(HitDistMeters, HitActor, bLeftHit, bRightHit))
	{
		// Safe buffer based on speed
		const float DesiredBuffer = TrafficVehicle->RulesComponent ?
			TrafficVehicle->RulesComponent->CalculateDesiredFollowingDistance(TrafficVehicle->CurrentSpeedKmph) : 10.0f;

		if (HitDistMeters < DesiredBuffer)
		{
			SetAIState(ERajasthanTrafficAIState::FollowingVehicle);
			OutThrottle = 0.0f;

			if (HitDistMeters < DesiredBuffer * 0.4f)
			{
				OutBrake = 1.0f; // Emergency brake
				TrafficVehicle->TriggerHorn(true);
			}
			else
			{
				// Progressive deceleration matching
				OutBrake = FMath::Clamp((DesiredBuffer - HitDistMeters) / DesiredBuffer, 0.2f, 0.8f);
			}
		}

		// Whisker avoidance: nudge steering away from sides
		if (bLeftHit && !bRightHit)
		{
			OutSteering = FMath::Clamp(OutSteering + 0.35f, -1.0f, 1.0f); // Steer right
		}
		else if (bRightHit && !bLeftHit)
		{
			OutSteering = FMath::Clamp(OutSteering - 0.35f, -1.0f, 1.0f); // Steer left
		}
	}
}

void ARajasthanTrafficVehicleController::ProcessLaneFollowing(float DeltaTime, float& OutThrottle, float& OutBrake, float& OutSteering)
{
	if (!TrafficVehicle || !RoadNetwork)
	{
		return;
	}

	FRajasthanLaneData Lane;
	if (!RoadNetwork->GetLaneData(TrafficVehicle->CurrentLaneID, Lane) || Lane.CenterlineWaypoints.Num() == 0)
	{
		return;
	}

	const FVector VehiclePos = TrafficVehicle->GetActorLocation();
	const int32 WaypointCount = Lane.CenterlineWaypoints.Num();

	// Check if vehicle arrived at current waypoint
	const float DistToCurrentWaypoint = FVector::Dist(VehiclePos, Lane.CenterlineWaypoints[TrafficVehicle->CurrentWaypointIndex]);
	if (DistToCurrentWaypoint < 450.0f) // 4.5m radius
	{
		TrafficVehicle->CurrentWaypointIndex++;

		// Reached end of lane: transition to next connecting lane
		if (TrafficVehicle->CurrentWaypointIndex >= WaypointCount)
		{
			const int32 NextLaneID = RoadNetwork->GetNextConnectingLane(TrafficVehicle->CurrentLaneID);
			if (NextLaneID != INDEX_NONE && NextLaneID != TrafficVehicle->CurrentLaneID)
			{
				TrafficVehicle->CurrentLaneID = NextLaneID;
				TrafficVehicle->CurrentWaypointIndex = 0;
				RoadNetwork->GetLaneData(NextLaneID, Lane);
			}
			else
			{
				TrafficVehicle->CurrentWaypointIndex = WaypointCount - 1;
			}
		}
	}

	// Pure Pursuit Lookahead Target
	const int32 TargetIdx = FMath::Clamp(TrafficVehicle->CurrentWaypointIndex, 0, Lane.CenterlineWaypoints.Num() - 1);
	const FVector TargetWaypoint = Lane.CenterlineWaypoints[TargetIdx];

	const FVector ToTarget = (TargetWaypoint - VehiclePos).GetSafeNormal2D();
	const FVector Forward = TrafficVehicle->GetActorForwardVector().GetSafeNormal2D();
	const FVector Right = TrafficVehicle->GetActorRightVector().GetSafeNormal2D();

	// Calculate steering angle via lateral cross product
	const float SteeringCross = FVector::CrossProduct(Forward, ToTarget).Z;
	OutSteering = FMath::Clamp(SteeringCross * 2.2f, -1.0f, 1.0f);

	// Throttle management toward posted speed limit
	const float TargetCruiseSpeed = TrafficVehicle->RulesComponent ?
		TrafficVehicle->RulesComponent->CalculateTargetSpeed(Lane.SpeedLimitKmph) : Lane.SpeedLimitKmph;

	if (TrafficVehicle->CurrentSpeedKmph < TargetCruiseSpeed)
	{
		OutThrottle = FMath::Clamp((TargetCruiseSpeed - TrafficVehicle->CurrentSpeedKmph) / 15.0f, 0.2f, 1.0f);
		OutBrake = 0.0f;
	}
	else
	{
		OutThrottle = 0.1f;
		OutBrake = 0.0f;
	}

	// Update lane occupancy tracking
	if (LaneManager)
	{
		const float DistAlongLane = float(TrafficVehicle->CurrentWaypointIndex) * 25.0f; // Approx meters
		LaneManager->RegisterVehicleInLane(TrafficVehicle, TrafficVehicle->CurrentLaneID, DistAlongLane);
	}
}

void ARajasthanTrafficVehicleController::ProcessStuckRecovery(float DeltaTime, float& OutThrottle, float& OutBrake, float& OutSteering)
{
	StuckRecoveryTimer -= DeltaTime;

	if (StuckRecoveryTimer > 0.6f)
	{
		// Reverse gear with opposite steering
		OutThrottle = 0.0f;
		OutBrake = 0.0f;
		OutSteering = -0.7f;
		if (TrafficVehicle)
		{
			// Reverse kinematic translation
			const FVector ReverseDelta = -TrafficVehicle->GetActorForwardVector() * (120.0f * DeltaTime);
			TrafficVehicle->AddActorWorldOffset(ReverseDelta, true);
		}
	}
	else if (StuckRecoveryTimer > 0.0f)
	{
		// Straighten up
		OutThrottle = 0.4f;
		OutBrake = 0.0f;
		OutSteering = 0.5f;
	}
	else
	{
		// Completed recovery maneuver
		SetAIState(ERajasthanTrafficAIState::Cruising);
	}
}

void ARajasthanTrafficVehicleController::EvaluateOvertakingOpportunity(float DeltaTime)
{
	if (!TrafficVehicle || !LaneManager || TrafficVehicle->VehicleSpecs.VehicleType == ERajasthanTrafficVehicleType::Tractor)
	{
		return;
	}

	if (TrafficVehicle->CurrentAIState == ERajasthanTrafficAIState::FollowingVehicle)
	{
		SlowLeaderFollowTimer += DeltaTime;
		if (SlowLeaderFollowTimer > 3.5f)
		{
			int32 TargetLane = INDEX_NONE;
			// In India, overtake on the right side
			if (LaneManager->CanSafelyChangeLane(TrafficVehicle, TrafficVehicle->CurrentLaneID, true, TargetLane))
			{
				TrafficVehicle->CurrentLaneID = TargetLane;
				TrafficVehicle->CurrentWaypointIndex = FMath::Max(0, TrafficVehicle->CurrentWaypointIndex);
				SetAIState(ERajasthanTrafficAIState::ChangingLanes);
				SlowLeaderFollowTimer = 0.0f;
			}
		}
	}
	else
	{
		SlowLeaderFollowTimer = 0.0f;
	}
}
