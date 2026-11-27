// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RajasthanVehicleCameraComponent.generated.h"

class USpringArmComponent;
class UCameraComponent;

UENUM(BlueprintType)
enum class ERajasthanVehicleCameraMode : uint8
{
	ChaseClose UMETA(DisplayName = "Chase Close"),
	ChaseFar UMETA(DisplayName = "Chase Far / Cinematic"),
	HoodBumper UMETA(DisplayName = "Hood / Bumper View"),
	CockpitInterior UMETA(DisplayName = "Cockpit / First Person")
};

/**
 * Multi-Perspective Vehicle Camera Component with smooth speed lag and collision handling
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehicleCameraComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehicleCameraComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Camera")
	void CycleCameraMode();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Camera")
	void SetCameraMode(ERajasthanVehicleCameraMode NewMode);

	UFUNCTION(BlueprintPure, Category = "Vehicle|Camera")
	ERajasthanVehicleCameraMode GetCameraMode() const { return ActiveCameraMode; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera")
	TObjectPtr<UCameraComponent> Camera;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera")
	ERajasthanVehicleCameraMode ActiveCameraMode = ERajasthanVehicleCameraMode::ChaseClose;

	void ApplyCameraPreset(ERajasthanVehicleCameraMode Mode);
};
