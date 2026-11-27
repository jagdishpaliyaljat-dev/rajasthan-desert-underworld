// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanVehicleTouchControlsWidget.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "Vehicles/RajasthanVehicleCameraComponent.h"
#include "Vehicles/RajasthanVehicleInteractionComponent.h"

URajasthanVehicleTouchControlsWidget::URajasthanVehicleTouchControlsWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bRequiresCursor = false;
	bPausesGameWhileActive = false;
}

void URajasthanVehicleTouchControlsWidget::NativeConstruct()
{
	Super::NativeConstruct();
	ControlledVehicle = Cast<ARajasthanBaseVehicle>(GetOwningPlayerPawn());
}

void URajasthanVehicleTouchControlsWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateVehicleInputs();
}

void URajasthanVehicleTouchControlsWidget::OnSteerLeftPressed()
{
	bSteerLeftHeld = true;
	TriggerHapticFeedback(1);
}

void URajasthanVehicleTouchControlsWidget::OnSteerLeftReleased()
{
	bSteerLeftHeld = false;
}

void URajasthanVehicleTouchControlsWidget::OnSteerRightPressed()
{
	bSteerRightHeld = true;
	TriggerHapticFeedback(1);
}

void URajasthanVehicleTouchControlsWidget::OnSteerRightReleased()
{
	bSteerRightHeld = false;
}

void URajasthanVehicleTouchControlsWidget::OnAcceleratorPressed()
{
	bAccelHeld = true;
	TriggerHapticFeedback(1);
}

void URajasthanVehicleTouchControlsWidget::OnAcceleratorReleased()
{
	bAccelHeld = false;
}

void URajasthanVehicleTouchControlsWidget::OnBrakePressed()
{
	bBrakeHeld = true;
	TriggerHapticFeedback(1);
}

void URajasthanVehicleTouchControlsWidget::OnBrakeReleased()
{
	bBrakeHeld = false;
}

void URajasthanVehicleTouchControlsWidget::OnHandbrakePressed()
{
	bHandbrakeHeld = true;
	TriggerHapticFeedback(2);
}

void URajasthanVehicleTouchControlsWidget::OnHandbrakeReleased()
{
	bHandbrakeHeld = false;
}

void URajasthanVehicleTouchControlsWidget::OnHornClicked()
{
	PlayUISound(ERajasthanUISoundType::WarningAlert);
	TriggerHapticFeedback(2);
	if (ControlledVehicle)
	{
		ControlledVehicle->TriggerHorn();
	}
}

void URajasthanVehicleTouchControlsWidget::OnCameraSwitchClicked()
{
	PlayUISound(ERajasthanUISoundType::TabSwitch);
	TriggerHapticFeedback(1);
	if (ControlledVehicle && ControlledVehicle->CameraComponent)
	{
		ControlledVehicle->CameraComponent->CycleCameraMode();
	}
}

void URajasthanVehicleTouchControlsWidget::OnExitVehicleClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(2);
	if (ControlledVehicle && ControlledVehicle->InteractionComponent)
	{
		ControlledVehicle->InteractionComponent->ExitDriverSeat();
	}
}

void URajasthanVehicleTouchControlsWidget::UpdateVehicleInputs()
{
	if (!ControlledVehicle)
	{
		ControlledVehicle = Cast<ARajasthanBaseVehicle>(GetOwningPlayerPawn());
		if (!ControlledVehicle) return;
	}

	// Calculate steering
	float Steer = 0.0f;
	if (bSteerLeftHeld) Steer -= 1.0f;
	if (bSteerRightHeld) Steer += 1.0f;
	ControlledVehicle->ApplySteering(Steer * SteeringSensitivity);

	// Calculate throttle & brake
	float Throttle = 0.0f;
	if (bAccelHeld) Throttle += 1.0f;
	if (bBrakeHeld) Throttle -= 1.0f;
	ControlledVehicle->ApplyThrottle(Throttle);

	ControlledVehicle->ApplyBraking(bBrakeHeld ? 1.0f : 0.0f);
	ControlledVehicle->ApplyHandbrake(bHandbrakeHeld);
}
