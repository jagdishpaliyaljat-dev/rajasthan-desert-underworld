// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "RajasthanPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

/**
 * AAA Player Controller for Rajasthan: The Desert Underworld
 * Handles Enhanced Input context switches, mobile touch controls, and UI navigation.
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ARajasthanPlayerController();

	virtual void BeginPlay() override;

	/** Input Mapping Contexts */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|MappingContexts")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|MappingContexts")
	TObjectPtr<UInputMappingContext> VehicleMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|MappingContexts")
	TObjectPtr<UInputMappingContext> MenuMappingContext;

	/** Switches input mode between on-foot, vehicle, and UI */
	UFUNCTION(BlueprintCallable, Category = "Input|Mode")
	void SwitchToOnFootInput();

	UFUNCTION(BlueprintCallable, Category = "Input|Mode")
	void SwitchToVehicleInput();

	UFUNCTION(BlueprintCallable, Category = "Input|Mode")
	void SwitchToMenuInput();

	/** Toggles mobile virtual joysticks / on-screen HUD buttons */
	UFUNCTION(BlueprintCallable, Category = "Input|Mobile")
	void SetMobileVirtualJoysticksEnabled(bool bEnabled);

protected:
	void SetupPlatformInputProfile();
};
