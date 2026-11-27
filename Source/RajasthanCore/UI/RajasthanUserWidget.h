// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RajasthanUserWidget.generated.h"

UENUM(BlueprintType)
enum class ERajasthanUISoundType : uint8
{
	ButtonClick UMETA(DisplayName = "Button Click"),
	ButtonHover UMETA(DisplayName = "Button Hover"),
	MenuOpen UMETA(DisplayName = "Menu Open"),
	MenuClose UMETA(DisplayName = "Menu Close"),
	TabSwitch UMETA(DisplayName = "Tab Switch"),
	WarningAlert UMETA(DisplayName = "Warning Alert"),
	SuccessTone UMETA(DisplayName = "Success Tone"),
	WantedStarAlert UMETA(DisplayName = "Wanted Star Alert")
};

/**
 * Base UserWidget for Rajasthan: The Desert Underworld
 * Implements mobile safe-zone alignment, haptic feedback triggers, and unified UI audio.
 */
UCLASS(Abstract)
class RAJASTHANCORE_API URajasthanUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URajasthanUserWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	/** Called when widget is presented onto the active UI stack */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Rajasthan|UI")
	void OnScreenOpened();

	/** Called when widget is removed or transitioned out */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Rajasthan|UI")
	void OnScreenClosed();

	/** Handles Android physical back button or Gamepad B / Keyboard Esc */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Rajasthan|UI")
	bool HandleBackNavigation();

	/** Triggers procedural/cued UI sound */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Audio")
	void PlayUISound(ERajasthanUISoundType SoundType);

	/** Fires Android haptic vibration on touch interaction */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Feedback")
	void TriggerHapticFeedback(int32 Intensity = 1);

	/** Applies screen safe-zone margins (avoiding camera hole punches & notches) */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Layout")
	FMargin CalculateSafeAreaPadding() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rajasthan|UI|Config")
	bool bAutoApplySafeArea = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rajasthan|UI|Config")
	bool bPausesGameWhileActive = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rajasthan|UI|Config")
	bool bRequiresCursor = true;
};
