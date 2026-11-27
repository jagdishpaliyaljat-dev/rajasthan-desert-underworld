// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "RajasthanTrafficSubsystem.generated.h"

class AActor;

/**
 * World Subsystem managing open-world traffic pooling, density, and culling for mobile and PC
 */
UCLASS()
class RAJASTHANCORE_API URajasthanTrafficSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Adjusts active density for hardware performance tiers */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Optimization")
	void SetMaxActiveVehicles(int32 MaxVehicles);

	UFUNCTION(BlueprintPure, Category = "Traffic")
	int32 GetCurrentActiveVehicleCount() const { return ActiveVehicles.Num(); }

	/** Registers an spawned traffic vehicle for tracking and LOD culling */
	UFUNCTION(BlueprintCallable, Category = "Traffic")
	void RegisterTrafficVehicle(AActor* VehicleActor);

	UFUNCTION(BlueprintCallable, Category = "Traffic")
	void UnregisterTrafficVehicle(AActor* VehicleActor);

	/** Performs distance check from player to despawn distant vehicles */
	UFUNCTION(BlueprintCallable, Category = "Traffic")
	void CullDistantVehicles(const FVector& PlayerLocation, float DespawnRadius = 15000.0f);

protected:
	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> ActiveVehicles;

	int32 MaxAllowedVehicles = 25; // 25 for mobile default, scalable up to 100 on PC
};
