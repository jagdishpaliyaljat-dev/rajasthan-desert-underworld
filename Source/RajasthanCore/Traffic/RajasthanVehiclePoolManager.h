// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanVehiclePoolManager.generated.h"

class ARajasthanTrafficVehicle;
class ARajasthanTrafficVehicleController;

/**
 * High-Efficiency Vehicle Pool Manager
 * Pre-instantiates and recycles vehicle actors to eliminate GC hitching and runtime allocations on mobile.
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehiclePoolManager : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehiclePoolManager();

	virtual void BeginPlay() override;

	/** Initializes the vehicle pool based on target capacity */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Pool")
	void InitializePool(int32 InitialCapacity = 30);

	/** Acquires an inactive vehicle of the requested category from the pool */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Pool")
	ARajasthanTrafficVehicle* AcquireVehicle(ERajasthanTrafficVehicleType DesiredType);

	/** Returns an active vehicle back to the dormant pool */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Pool")
	void ReleaseVehicle(ARajasthanTrafficVehicle* Vehicle);

	/** Total active vehicles currently circulating */
	UFUNCTION(BlueprintPure, Category = "Traffic|Pool")
	int32 GetActiveCount() const { return ActiveVehicles.Num(); }

	/** Total dormant vehicles waiting in pool */
	UFUNCTION(BlueprintPure, Category = "Traffic|Pool")
	int32 GetDormantCount() const { return DormantPool.Num(); }

	/** All currently active vehicles */
	const TArray<ARajasthanTrafficVehicle*>& GetActiveVehicles() const { return ActiveVehicles; }

protected:
	UPROPERTY(Transient)
	TArray<TObjectPtr<ARajasthanTrafficVehicle>> DormantPool;

	UPROPERTY(Transient)
	TArray<TObjectPtr<ARajasthanTrafficVehicle>> ActiveVehicles;

	/** Spawns a new vehicle actor into the dormant pool */
	ARajasthanTrafficVehicle* SpawnPoolActor(ERajasthanTrafficVehicleType Type);
};
