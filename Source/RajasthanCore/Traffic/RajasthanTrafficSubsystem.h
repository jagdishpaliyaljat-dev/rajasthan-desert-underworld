// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficSubsystem.generated.h"

class AActor;
class URajasthanRoadNetworkManager;
class URajasthanLaneManager;
class URajasthanTrafficSignalManager;
class URajasthanVehiclePoolManager;
class URajasthanTrafficSpawnerComponent;
class URajasthanTrafficDespawnerComponent;
class URajasthanTrafficDensityManager;
class URajasthanTrafficDebugManager;

/**
 * World Subsystem orchestrating the Phase 6 Advanced Traffic AI System
 * Coordinates road network graphs, multi-lane discipline, traffic signals, object pooling,
 * dynamic density scalability, and Android performance optimization.
 */
UCLASS()
class RAJASTHANCORE_API URajasthanTrafficSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Sets dynamic traffic density level */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Optimization")
	void SetTrafficDensity(ERajasthanTrafficDensityLevel DensityLevel);

	/** Preempts traffic light intersection for incoming emergency vehicle */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Signals")
	void TriggerEmergencyPreemption(int32 IntersectionID, int32 PrioritySegmentID, float DurationSec = 15.0f);

	/** Restores traffic signal cycle to normal */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Signals")
	void ClearEmergencyPreemption(int32 IntersectionID);

	/** Retrieves live traffic simulation telemetry */
	UFUNCTION(BlueprintPure, Category = "Traffic|Telemetry")
	FRajasthanTrafficTelemetry GetTrafficTelemetry() const;

	/** Toggles in-game debug visualization */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Debug")
	void SetTrafficDebugVisuals(bool bEnable);

	/** Road Network Manager Accessor */
	UFUNCTION(BlueprintPure, Category = "Traffic|Roads")
	URajasthanRoadNetworkManager* GetRoadNetworkManager() const { return RoadNetworkManager; }

	/** Traffic Signal Manager Accessor */
	UFUNCTION(BlueprintPure, Category = "Traffic|Signals")
	URajasthanTrafficSignalManager* GetTrafficSignalManager() const { return SignalManager; }

	/** Vehicle Pool Manager Accessor */
	UFUNCTION(BlueprintPure, Category = "Traffic|Pool")
	URajasthanVehiclePoolManager* GetVehiclePoolManager() const { return PoolManager; }

	/** Legacy Phase 1 Compatibility Interface */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Legacy")
	void SetMaxActiveVehicles(int32 MaxVehicles);

	UFUNCTION(BlueprintPure, Category = "Traffic|Legacy")
	int32 GetCurrentActiveVehicleCount() const;

	UFUNCTION(BlueprintCallable, Category = "Traffic|Legacy")
	void RegisterTrafficVehicle(AActor* VehicleActor);

	UFUNCTION(BlueprintCallable, Category = "Traffic|Legacy")
	void UnregisterTrafficVehicle(AActor* VehicleActor);

	UFUNCTION(BlueprintCallable, Category = "Traffic|Legacy")
	void CullDistantVehicles(const FVector& PlayerLocation, float DespawnRadius = 15000.0f);

protected:
	UPROPERTY(Transient)
	TObjectPtr<URajasthanRoadNetworkManager> RoadNetworkManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanLaneManager> LaneManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficSignalManager> SignalManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanVehiclePoolManager> PoolManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficSpawnerComponent> SpawnerComponent;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficDespawnerComponent> DespawnerComponent;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficDensityManager> DensityManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficDebugManager> DebugManager;
};
