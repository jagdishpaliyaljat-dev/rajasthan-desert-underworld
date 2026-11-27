// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/RajasthanPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Settings/RajasthanGameUserSettings.h"

ARajasthanPlayerController::ARajasthanPlayerController()
{
	bShowMouseCursor = false;
	DefaultMouseCursor = EMouseCursor::Default;
}

void ARajasthanPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SwitchToOnFootInput();
	SetupPlatformInputProfile();
}

void ARajasthanPlayerController::SwitchToOnFootInput()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->ClearAllMappings();
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
	bShowMouseCursor = false;
}

void ARajasthanPlayerController::SwitchToVehicleInput()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->ClearAllMappings();
		if (VehicleMappingContext)
		{
			Subsystem->AddMappingContext(VehicleMappingContext, 0);
		}
	}

	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
	bShowMouseCursor = false;
}

void ARajasthanPlayerController::SwitchToMenuInput()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->ClearAllMappings();
		if (MenuMappingContext)
		{
			Subsystem->AddMappingContext(MenuMappingContext, 1);
		}
	}

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
	bShowMouseCursor = true;
}

void ARajasthanPlayerController::SetMobileVirtualJoysticksEnabled(bool bEnabled)
{
	if (bEnabled)
	{
		ActivateTouchInterface(DefaultTouchInterface);
	}
	else
	{
		ActivateTouchInterface(nullptr);
	}
}

void ARajasthanPlayerController::SetupPlatformInputProfile()
{
#if PLATFORM_ANDROID
	// Auto-enable virtual touch controls on mobile devices
	SetMobileVirtualJoysticksEnabled(true);
#else
	SetMobileVirtualJoysticksEnabled(false);
#endif
}
