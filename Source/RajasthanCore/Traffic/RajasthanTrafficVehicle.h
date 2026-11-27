// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficVehicle.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UAudioComponent;
class URajasthanTrafficRulesComponent;
class URajasthanTrafficVehicleController;

/**
 * High-Performance Open-World AI Traffic Vehicle Pawn
 * Engineered for mobile performance on Android with 3-tier LOD simulation and pooling support.
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanTrafficVehicle : public APawn
{
	GENERATED_BODY()

public:
	ARajasthanTrafficVehicle();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	/** Vehicle Components */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Components")
	TObjectPtr<UBoxComponent> CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Components")
	TObjectPtr<UStaticMeshComponent> VehicleMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Components")
	TObjectPtr<UAudioComponent> EngineAudio;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Components")
	TObjectPtr<UAudioComponent> HornAudio;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Components")
	TObjectPtr<UAudioComponent> SirenAudio;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Components")
	TObjectPtr<URajasthanTrafficRulesComponent> RulesComponent;

	/** Vehicle Specifications & AI State */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Specs")
	FRajasthanTrafficVehicleConfig VehicleSpecs;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	ERajasthanTrafficAIState CurrentAIState = ERajasthanTrafficAIState::Cruising;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	ERajasthanTrafficLODTier CurrentLODTier = ERajasthanTrafficLODTier::NearFullPhysics;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	int32 CurrentLaneID = INDEX_NONE;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	int32 CurrentWaypointIndex = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	float CurrentSpeedKmph = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	float ThrottleInput = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	float BrakeInput = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|State")
	float SteeringInput = 0.0f;

	/** Emergency Vehicle Siren and Light State */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Emergency")
	bool bSirenActive = false;

	/** Forward Obstacle Sensing Raycasts */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Sensors")
	bool PerformForwardSensorTraces(float& OutHitDistanceMeters, AActor*& OutHitActor, bool& bHitLeftWhisker, bool& bHitRightWhisker);

	/** Activates vehicle from the object pool */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Pool")
	void ActivateFromPool(const FVector& SpawnLocation, const FRotator& SpawnRotation, int32 AssignedLaneID, ERajasthanTrafficVehicleType InType);

	/** Deactivates vehicle and returns it to the dormant pool */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Pool")
	void ReturnToPool();

	/** Updates LOD tier based on distance to player character */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Optimization")
	void UpdateDistanceLOD(float DistanceToPlayerMeters);

	/** Triggers Indian traffic horn tap */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Audio")
	void TriggerHorn(bool bEmergencyBlast = false);

	/** Sets driving throttle, brake, and steering inputs with physical smoothing */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Control")
	void SetDrivingInputs(float InThrottle, float InBrake, float InSteering);

	/** Kinematic movement integration for mobile performance */
	void SimulateKinematicMovement(float DeltaTime);

protected:
	float HornCooldownTimer = 0.0f;
	float StuckTimer = 0.0f;
	FVector LastCheckedLocation = FVector::ZeroVector;
};
