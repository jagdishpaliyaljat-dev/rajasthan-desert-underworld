// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanUIManagerSubsystem.generated.h"

class URajasthanNotificationWidget;

UENUM(BlueprintType)
enum class ERajasthanUIMode : uint8
{
	None UMETA(DisplayName = "No UI"),
	MainMenu UMETA(DisplayName = "Cinematic Main Menu"),
	LoadingScreen UMETA(DisplayName = "Interactive Loading Screen"),
	GameplayHUD UMETA(DisplayName = "Active Open World HUD"),
	InVehicleHUD UMETA(DisplayName = "Driving HUD with Speedometer"),
	PauseMenu UMETA(DisplayName = "Pause & Settings Menu"),
	WorldMap UMETA(DisplayName = "Interactive Rajasthan World Map"),
	Settings UMETA(DisplayName = "Configuration & Scalability Settings"),
	Garage UMETA(DisplayName = "Garage & Vehicle Selection"),
	Smartphone UMETA(DisplayName = "In-Game Smartphone OS"),
	Cinematic UMETA(DisplayName = "Letterboxed Cinematic Cutscene")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnUIModeChangedEx, ERajasthanUIMode, NewMode, ERajasthanUIMode, PreviousMode);

/**
 * AAA Central UI Manager Subsystem controlling widget stacks, modals, transitions and input modes.
 */
UCLASS()
class RAJASTHANCORE_API URajasthanUIManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	URajasthanUIManagerSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Transitions the primary UI state and re-routes player input */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI")
	void SetUIMode(ERajasthanUIMode NewMode);

	UFUNCTION(BlueprintPure, Category = "Rajasthan|UI")
	ERajasthanUIMode GetUIMode() const { return CurrentUIMode; }

	UFUNCTION(BlueprintPure, Category = "Rajasthan|UI")
	ERajasthanUIMode GetPreviousUIMode() const { return PreviousUIMode; }

	/** Pushes a modal widget onto the stack */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Stack")
	void PushModalWidget(URajasthanUserWidget* ModalWidget);

	/** Pops the top-most modal widget from the stack */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Stack")
	URajasthanUserWidget* PopModalWidget();

	/** Clears all active modal widgets and restores gameplay input */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Stack")
	void ClearAllModals();

	/** Displays a notification banner across any screen */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Notification")
	void ShowNotification(FText Title, FText Message, int32 Severity = 0, float Duration = 4.0f);

	/** Toggles Pause Menu */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Shortcuts")
	void TogglePauseMenu();

	/** Toggles In-Game Smartphone */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Shortcuts")
	void ToggleSmartphone();

	/** Toggles World Map */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Shortcuts")
	void ToggleWorldMap();

	UPROPERTY(BlueprintAssignable, Category = "Rajasthan|UI|Events")
	FOnUIModeChangedEx OnUIModeChangedEx;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI")
	ERajasthanUIMode CurrentUIMode;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI")
	ERajasthanUIMode PreviousUIMode;

	UPROPERTY(Transient)
	TArray<TObjectPtr<URajasthanUserWidget>> ModalStack;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanNotificationWidget> ActiveNotificationWidget;

	void UpdateInputModeForState(ERajasthanUIMode Mode);
};
