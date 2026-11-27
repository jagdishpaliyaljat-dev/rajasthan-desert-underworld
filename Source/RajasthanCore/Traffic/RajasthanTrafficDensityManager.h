// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficDensityManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDensityLevelChanged, ERajasthanTrafficDensityLevel, NewLevel, int32, TargetVehicleCount);

/**
 * Traffic Density & Dynamic Hardware Scalability Manager
 * Automatically scales traffic density across Android tiers and adapts in real-time if frame rates drop.
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanTrafficDensityManager : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanTrafficDensityManager();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Sets target density level preset */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Density")
	void SetDensityLevel(ERajasthanTrafficDensityLevel InLevel);

	/** Returns current density preset */
	UFUNCTION(BlueprintPure, Category = "Traffic|Density")
	ERajasthanTrafficDensityLevel GetDensityLevel() const { return CurrentDensityLevel; }

	/** Returns target vehicle count for active density level */
	UFUNCTION(BlueprintPure, Category = "Traffic|Density")
	int32 GetTargetVehicleCount() const;

	/** Returns despawn distance threshold for active density level */
	UFUNCTION(BlueprintPure, Category = "Traffic|Density")
	float GetDespawnRadiusMeters() const;

	/** Enables or disables adaptive frame-rate throttling */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Density")
	void SetAdaptiveThrottlingEnabled(bool bEnabled) { bAdaptiveThrottling = bEnabled; }

	UPROPERTY(BlueprintAssignable, Category = "Traffic|Density")
	FOnDensityLevelChanged OnDensityLevelChanged;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Density")
	ERajasthanTrafficDensityLevel UserPreferredDensity = ERajasthanTrafficDensityLevel::Medium;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Traffic|Density")
	ERajasthanTrafficDensityLevel CurrentDensityLevel = ERajasthanTrafficDensityLevel::Medium;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Density")
	bool bAdaptiveThrottling = true;

	float LowFPSTimer = 0.0f;
	float HighFPSTimer = 0.0f;
	float RollingAverageFPS = 60.0f;

	void EvaluatePerformanceThrottle(float DeltaTime);
	void StepDownDensity();
	void StepUpDensity();
};
