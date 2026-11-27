// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Vehicles/RajasthanVehicleTypes.h"
#include "RajasthanTrafficTypes.generated.h"

/**
 * 10 Distinct AI Vehicle Categories specified for the Rajasthan Open-World Simulation
 */
UENUM(BlueprintType)
enum class ERajasthanTrafficVehicleType : uint8
{
	Car UMETA(DisplayName = "Sedan / Hatchback (Swift, Creta, City)"),
	SUV UMETA(DisplayName = "4x4 SUV (Thar, Scorpio N, Bolero, Fortuner)"),
	Motorcycle UMETA(DisplayName = "Motorcycle (Royal Enfield Classic 350, Pulsar, Splendor)"),
	Scooter UMETA(DisplayName = "Scooter (Activa, Chetak, Jupiter)"),
	AutoRickshaw UMETA(DisplayName = "Auto-Rickshaw (3-Wheeler CNG Tuk-Tuk)"),
	Bus UMETA(DisplayName = "City & Interstate Bus (Rajasthan Roadways Express)"),
	Truck UMETA(DisplayName = "Heavy Cargo Truck (Tata 1613, Ashok Leyland)"),
	Tractor UMETA(DisplayName = "Rural Farm Tractor (Mahindra 575 with Trolley)"),
	PoliceVehicle UMETA(DisplayName = "Police Patrol Vehicle (Rajasthan Police Bolero)"),
	Ambulance UMETA(DisplayName = "Emergency Ambulance (108 National Health Mission)")
};

/**
 * Driving AI Behavioral State Machine
 */
UENUM(BlueprintType)
enum class ERajasthanTrafficAIState : uint8
{
	Cruising UMETA(DisplayName = "Cruising Lane"),
	FollowingVehicle UMETA(DisplayName = "Following Preceding Vehicle"),
	StoppingAtSignal UMETA(DisplayName = "Stopping At Traffic Light"),
	WaitingAtIntersection UMETA(DisplayName = "Waiting At Uncontrolled Intersection"),
	ChangingLanes UMETA(DisplayName = "Changing Lanes"),
	YieldingToEmergency UMETA(DisplayName = "Pulling Over For Emergency Siren"),
	ObstacleAvoidance UMETA(DisplayName = "Avoiding Roadblock / Stalled Obstacle"),
	RecoveringStuck UMETA(DisplayName = "Executing Stuck Recovery Maneuver"),
	EmergencyPriority UMETA(DisplayName = "Emergency Siren Response Mode"),
	InactiveInPool UMETA(DisplayName = "Inactive Inside Vehicle Pool")
};

/**
 * Road Category and Urban Hierarchy
 */
UENUM(BlueprintType)
enum class ERajasthanRoadType : uint8
{
	Highway UMETA(DisplayName = "NH48 Expressway / Bypass (High Speed)"),
	ArterialAvenue UMETA(DisplayName = "MI Road Commercial Avenue (Multi-Lane)"),
	MarketStreet UMETA(DisplayName = "Johari / Bapu Bazaar (Narrow Walled City)"),
	Residential UMETA(DisplayName = "Residential Colony Street (Low Speed)"),
	Roundabout UMETA(DisplayName = "Traffic Circle / Roundabout (Panch Batti)"),
	FlyoverBridge UMETA(DisplayName = "Railway Flyover Bridge (Elevated)"),
	RuralDirt UMETA(DisplayName = "Outskirts Dirt & Badlands Track")
};

/**
 * Traffic Signal State
 */
UENUM(BlueprintType)
enum class ERajasthanSignalColor : uint8
{
	Red UMETA(DisplayName = "Red (Stop Behind Line)"),
	Yellow UMETA(DisplayName = "Yellow (Prepare to Stop / Clear Junction)"),
	Green UMETA(DisplayName = "Green (Proceed Ahead)")
};

/**
 * Dynamic Traffic Density Presets (Optimized for Android to High-End PC)
 */
UENUM(BlueprintType)
enum class ERajasthanTrafficDensityLevel : uint8
{
	VeryLow UMETA(DisplayName = "Very Low (Low-End Android: 5-10 Active Vehicles)"),
	Low UMETA(DisplayName = "Low (Budget Android: 15-20 Active Vehicles)"),
	Medium UMETA(DisplayName = "Medium (Balanced Android: 25-35 Active Vehicles)"),
	High UMETA(DisplayName = "High (Flagship Android: 45-60 Active Vehicles)"),
	Ultra UMETA(DisplayName = "Ultra (PC / High-End Console: 75-100+ Vehicles)")
};

/**
 * Android Performance LOD Tier for Traffic Simulation
 */
UENUM(BlueprintType)
enum class ERajasthanTrafficLODTier : uint8
{
	NearFullPhysics UMETA(DisplayName = "LOD 0: Full Physics & Sensors (< 40m)"),
	MidKinematic UMETA(DisplayName = "LOD 1: Kinematic Spline & Box Collision (40m - 100m)"),
	FarTopological UMETA(DisplayName = "LOD 2: Low-Frequency Topological Stepping (100m - 200m)"),
	Culled UMETA(DisplayName = "LOD 3: Inactive / Despawn Target (> 200m)")
};

/**
 * Per-Category Driving Dynamics & Physical Envelope Configuration
 */
USTRUCT(BlueprintType)
struct FRajasthanTrafficVehicleConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	ERajasthanTrafficVehicleType VehicleType = ERajasthanTrafficVehicleType::Car;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float MaxSpeedKmph = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float NormalAcceleration = 3.2f; // m/s^2

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float NormalBraking = 4.5f; // m/s^2

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float EmergencyBraking = 8.5f; // m/s^2

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float MaxSteeringAngle = 35.0f; // Degrees

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float VehicleLength = 450.0f; // cm

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float VehicleWidth = 180.0f; // cm

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float SafeHeadwayTimeSec = 1.8f; // Time buffer in seconds to vehicle ahead

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float MinimumStandstillDistance = 350.0f; // cm buffer when fully stopped

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	bool bIsEmergencyVehicle = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float EngineAudioPitchBase = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Config")
	float HornPitch = 1.0f;

	/** Factory helper returning standard configurations for all 10 categories */
	static FRajasthanTrafficVehicleConfig GetDefaultConfigForType(ERajasthanTrafficVehicleType InType);
};

/**
 * Single Traffic Lane Definition within a Road Segment
 */
USTRUCT(BlueprintType)
struct FRajasthanLaneData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	int32 LaneID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	int32 ParentSegmentID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	int32 LaneIndexFromLeft = 0; // 0 = Leftmost (driving side in India), 1 = Right/Overtaking

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	float LaneWidth = 350.0f; // cm (3.5 meters standard road lane)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	float SpeedLimitKmph = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	bool bIsForwardDirection = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	int32 LeftNeighborLaneID = INDEX_NONE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	int32 RightNeighborLaneID = INDEX_NONE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lane")
	TArray<FVector> CenterlineWaypoints;
};

/**
 * Road Segment connecting two nodes in the road graph
 */
USTRUCT(BlueprintType)
struct FRajasthanRoadSegment
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	int32 SegmentID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	int32 StartNodeID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	int32 EndNodeID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	ERajasthanRoadType RoadType = ERajasthanRoadType::ArterialAvenue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	int32 ForwardLanesCount = 2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	int32 BackwardLanesCount = 2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	float SegmentLengthMeters = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	float SpeedLimitKmph = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	TArray<int32> LaneIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Segment")
	bool bIsOneWay = false;
};

/**
 * Road Intersection Junction connecting 3 or more road segments
 */
USTRUCT(BlueprintType)
struct FRajasthanIntersectionData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	int32 IntersectionID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	FName IntersectionName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	FVector CenterLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	float ClearanceRadius = 1500.0f; // cm

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	bool bHasTrafficLight = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	TArray<int32> IncomingSegmentIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	TArray<int32> OutgoingSegmentIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	int32 ActiveGreenPhaseIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	float CurrentPhaseElapsedSec = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	float GreenPhaseDurationSec = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	float YellowPhaseDurationSec = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intersection")
	bool bEmergencyPreempted = false;
};

/**
 * Real-time Traffic Telemetry Data for Debugging & Android Profiling
 */
USTRUCT(BlueprintType)
struct FRajasthanTrafficTelemetry
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	int32 TotalActiveVehicles = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	int32 TotalPooledVehicles = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	int32 VehiclesLOD0_FullPhysics = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	int32 VehiclesLOD1_Kinematic = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	int32 VehiclesLOD2_Topological = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	float AverageTickTimeMicroseconds = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	int32 TotalSensorRaycastsThisFrame = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	ERajasthanTrafficDensityLevel CurrentDensityLevel = ERajasthanTrafficDensityLevel::Medium;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	float CurrentSimulationFPS = 60.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Telemetry")
	bool bAdaptiveThrottlingActive = false;
};
