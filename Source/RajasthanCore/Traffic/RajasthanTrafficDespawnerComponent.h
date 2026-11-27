// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficDespawnerComponent.generated.h"

class URajasthanVehiclePoolManager;
class ARajasthanTrafficVehicle;

/**
 * Traffic Despawner Component
 * Culls distant, behind-camera, or disabled vehicles and updates distance LODs on active vehicles.
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanTrafficDespawnerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanTrafficDespawnerComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Setup(URajasthanVehiclePoolManager* InPoolManager);

	/** Performs distance checks, camera frustum checks, and LOD updates */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Despawning")
	void ProcessDespawningAndLODs(const FVector& PlayerLocation, const FVector& PlayerForward);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Despawning")
	float MaxDespawnRadiusMeters = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Despawning")
	float BehindPlayerDespawnDistanceMeters = 65.0f;

protected:
	UPROPERTY(Transient)
	TObjectPtr<URajasthanVehiclePoolManager> PoolManager;

	float EvaluationTimer = 0.0f;
	float EvaluationIntervalSec = 1.0f; // 1Hz check prevents CPU overhead on Android
};
