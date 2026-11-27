// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "World/RajasthanWorldTypes.h"
#include "RajasthanTrafficSpawnerComponent.generated.h"

class URajasthanRoadNetworkManager;
class URajasthanVehiclePoolManager;
class URajasthanTrafficDensityManager;

/**
 * Traffic Spawner Component
 * Manages annulus ring spawning, player vision cone exclusion, district vehicle weighting, and collision-free road placement.
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanTrafficSpawnerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanTrafficSpawnerComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Links external dependencies */
	void Setup(URajasthanRoadNetworkManager* InRoadNetwork, URajasthanVehiclePoolManager* InPoolManager, URajasthanTrafficDensityManager* InDensityManager);

	/** Attempts to spawn a single traffic vehicle around the player */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Spawning")
	bool TrySpawnTrafficVehicle(const FVector& PlayerLocation, const FVector& PlayerForward);

	/** Selects a realistic vehicle category based on the current district */
	UFUNCTION(BlueprintPure, Category = "Traffic|Spawning")
	ERajasthanTrafficVehicleType PickCategoryForDistrict(EJaipurDistrict District) const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Spawning")
	float MinSpawnRadiusMeters = 55.0f; // 55 meters

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Spawning")
	float MaxSpawnRadiusMeters = 160.0f; // 160 meters

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Spawning")
	float SpawnIntervalSec = 1.2f;

protected:
	UPROPERTY(Transient)
	TObjectPtr<URajasthanRoadNetworkManager> RoadNetwork;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanVehiclePoolManager> PoolManager;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanTrafficDensityManager> DensityManager;

	float SpawnTimer = 0.0f;

	bool IsLocationInsidePlayerVisionCone(const FVector& CandidatePos, const FVector& PlayerPos, const FVector& PlayerForward) const;
	bool IsSpawnLocationClear(const FVector& TestLocation, float ClearanceRadiusCm = 350.0f) const;
};
