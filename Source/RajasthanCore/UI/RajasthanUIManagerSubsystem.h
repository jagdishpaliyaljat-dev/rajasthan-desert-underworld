// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "RajasthanUIManagerSubsystem.generated.h"

UENUM(BlueprintType)
enum class ERajasthanUIMode : uint8
{
	GameplayHUD UMETA(DisplayName = "Active Open World HUD"),
	InVehicleHUD UMETA(DisplayName = "Driving HUD with Speedometer"),
	InventoryScreen UMETA(DisplayName = "Inventory & Equipment Screen"),
	PauseMenu UMETA(DisplayName = "Pause & Settings Menu"),
	Cinematic UMETA(DisplayName = "Letterboxed Cinematic Mode")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUIModeChanged, ERajasthanUIMode, NewMode);

/**
 * GameInstance Subsystem managing UI screen transitions and HUD lifecycle
 */
UCLASS()
class RAJASTHANCORE_API URajasthanUIManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	URajasthanUIManagerSubsystem();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void SetUIMode(ERajasthanUIMode NewMode);

	UFUNCTION(BlueprintPure, Category = "UI")
	ERajasthanUIMode GetUIMode() const { return CurrentUIMode; }

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowMissionNotification(FText Title, FText Message);

	UPROPERTY(BlueprintAssignable, Category = "UI|Events")
	FOnUIModeChanged OnUIModeChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	ERajasthanUIMode CurrentUIMode;
};
