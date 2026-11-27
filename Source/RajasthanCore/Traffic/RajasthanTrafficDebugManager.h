// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficDebugManager.generated.h"

class URajasthanRoadNetworkManager;
class URajasthanVehiclePoolManager;
class URajasthanTrafficDensityManager;

/**
 * Developer Traffic Debugging and Android Profiling Manager
 * Provides console visualizers for road networks, lane centerlines, forward sensor rays, AI state, and telemetry.
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanTrafficDebugManager : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanTrafficDebugManager();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Setup(URajasthanRoadNetworkManager* InRoadNetwork, URajasthanVehiclePoolManager* InPoolManager, URajasthanTrafficDensityManager* InDensityManager);

	/** Toggles debug overlay visualizer */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Debug")
	void ToggleDebugOverlay(bool bEnable);

	/** Queries current telemetry for HUD and performance reports */
	UFUNCTION(BlueprintPure, Category = "Traffic|Debug")
	FRajasthanTrafficTelemetry GetCurrentTelemetry() const { return CachedTelemetry; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Debug")
	bool bShowRoadNetworkLines = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Debug")
	bool bShowSensorRaycasts = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Debug")
	bool bShowVehicleAIStateText = false;

protected:
	UPROPERTY(Transient)
	TObjectPtr<URajasthanRoadNetworkManager> RoadNetwork;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanVehiclePoolManager> PoolManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficDensityManager> DensityManager;

	FRajasthanTrafficTelemetry CachedTelemetry;

	void UpdateTelemetryData(float DeltaTime);
	void DrawDebugVisuals();
};
