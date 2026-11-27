// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Player/RajasthanInteractableInterface.h"
#include "Vehicles/RajasthanVehicleTypes.h"
#include "RajasthanBaseVehicle.generated.h"

class URajasthanVehiclePhysicsComponent;
class URajasthanVehicleEngineComponent;
class URajasthanVehicleDamageComponent;
class URajasthanVehicleFuelComponent;
class URajasthanVehicleCustomizationComponent;
class URajasthanVehicleCameraComponent;
class URajasthanVehicleInteractionComponent;
class USkeletalMeshComponent;
class UBoxComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleSpeedChanged, float, SpeedKmph);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleGearChanged, ERajasthanGear, NewGear);

/**
 * AAA Modular Base Vehicle Pawn for Rajasthan: The Desert Underworld
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanBaseVehicle : public APawn, public IRajasthanInteractableInterface
{
	GENERATED_BODY()

public:
	ARajasthanBaseVehicle();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Vehicle Mesh and Collision */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<USkeletalMeshComponent> VehicleMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<UBoxComponent> InteractionTrigger;

	/** Modular Subsystems */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<URajasthanVehiclePhysicsComponent> PhysicsComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<URajasthanVehicleEngineComponent> EngineComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<URajasthanVehicleDamageComponent> DamageComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<URajasthanVehicleFuelComponent> FuelComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<URajasthanVehicleCustomizationComponent> CustomizationComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<URajasthanVehicleCameraComponent> CameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Components")
	TObjectPtr<URajasthanVehicleInteractionComponent> InteractionComponent;

	/** Vehicle Configuration */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Config")
	FName VehicleID;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Config")
	FText VehicleDisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Config")
	ERajasthanVehicleCategory VehicleCategory;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle|Config")
	FRajasthanVehiclePerformanceData PerformanceSpecs;

	/** Driving Input Functions (Bound to Mobile Touch and Gamepad) */
	UFUNCTION(BlueprintCallable, Category = "Vehicle|Input")
	void ApplyThrottle(float ThrottleValue);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Input")
	void ApplySteering(float SteeringValue);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Input")
	void ApplyBraking(float BrakeValue);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Input")
	void ApplyHandbrake(bool bEngaged);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Input")
	void TriggerHorn();

	UFUNCTION(BlueprintPure, Category = "Vehicle|Telemetry")
	float GetCurrentSpeedKmph() const;

	UFUNCTION(BlueprintPure, Category = "Vehicle|Telemetry")
	ERajasthanGear GetCurrentGear() const;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnVehicleSpeedChanged OnSpeedChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnVehicleGearChanged OnGearChanged;

	/** IRajasthanInteractableInterface Implementation */
	virtual FText GetInteractionPrompt_Implementation(APawn* Interactor) override;
	virtual bool CanInteract_Implementation(APawn* Interactor) override;
	virtual bool PerformInteraction_Implementation(APawn* Interactor) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
	float CurrentThrottle = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
	float CurrentSteering = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
	float CurrentBrake = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
	bool bHandbrakeEngaged = false;
};
