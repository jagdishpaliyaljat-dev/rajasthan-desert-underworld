// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Vehicles/RajasthanVehicleTypes.h"
#include "RajasthanVehicleEngineComponent.generated.h"

/**
 * Vehicle Engine & Transmission Component managing torque, RPM, and gear shifting
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehicleEngineComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehicleEngineComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetThrottleInput(float Value);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Engine")
	void StartEngine();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Engine")
	void StopEngine();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Engine")
	void ShiftGearUp();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Engine")
	void ShiftGearDown();

	UFUNCTION(BlueprintPure, Category = "Vehicle|Engine")
	bool IsEngineRunning() const { return bEngineRunning; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Engine")
	float GetEngineRPM() const { return CurrentRPM; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Engine")
	ERajasthanGear GetCurrentGear() const { return CurrentGear; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Vehicle|Engine")
	ERajasthanTransmissionType TransmissionType = ERajasthanTransmissionType::Automatic;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Engine")
	bool bEngineRunning = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Engine")
	float CurrentThrottle = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Engine")
	float CurrentRPM = 800.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Engine")
	ERajasthanGear CurrentGear = ERajasthanGear::First;

	TArray<float> GearRatios;

	void UpdateRPMAndShifting(float DeltaTime);
	void ApplyDriveForces(float DeltaTime);
};
