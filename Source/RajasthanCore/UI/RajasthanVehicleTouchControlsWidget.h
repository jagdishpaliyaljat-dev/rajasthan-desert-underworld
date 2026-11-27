// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanVehicleTouchControlsWidget.generated.h"

class ARajasthanBaseVehicle;

/**
 * Mobile-optimized on-screen driving controls HUD widget
 */
UCLASS()
class RAJASTHANCORE_API URajasthanVehicleTouchControlsWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanVehicleTouchControlsWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Touch Button Event Handlers
	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnSteerLeftPressed();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnSteerLeftReleased();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnSteerRightPressed();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnSteerRightReleased();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnAcceleratorPressed();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnAcceleratorReleased();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnBrakePressed();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnBrakeReleased();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnHandbrakePressed();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnHandbrakeReleased();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnHornClicked();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnCameraSwitchClicked();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Touch")
	void OnExitVehicleClicked();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Touch")
	float SteeringSensitivity = 1.0f;

protected:
	UPROPERTY(Transient)
	TObjectPtr<ARajasthanBaseVehicle> ControlledVehicle;

	bool bSteerLeftHeld = false;
	bool bSteerRightHeld = false;
	bool bAccelHeld = false;
	bool bBrakeHeld = false;
	bool bHandbrakeHeld = false;

	void UpdateVehicleInputs();
};
