// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RajasthanTouchControlsWidget.generated.h"

class APlayerCharacter;

/**
 * Mobile On-Screen Touch Controls HUD for Android
 * Implements Virtual Joystick, Camera Swipe Zone, and Action Buttons (Jump, Crouch, Interact, Attack)
 */
UCLASS()
class RAJASTHANCORE_API URajasthanTouchControlsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URajasthanTouchControlsWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InTouchEvent) override;
	virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InTouchEvent) override;
	virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InTouchEvent) override;

	/** Action Button Tap Handlers (Can be invoked via Blueprint Button OnClicked as well) */
	UFUNCTION(BlueprintCallable, Category = "TouchControls")
	void OnJumpButtonPressed();

	UFUNCTION(BlueprintCallable, Category = "TouchControls")
	void OnCrouchButtonPressed();

	UFUNCTION(BlueprintCallable, Category = "TouchControls")
	void OnInteractButtonPressed();

	UFUNCTION(BlueprintCallable, Category = "TouchControls")
	void OnAttackButtonPressed();

	/** Updates contextual interaction label dynamically */
	UFUNCTION(BlueprintCallable, Category = "TouchControls")
	void SetInteractionPrompt(bool bVisible, const FText& PromptText);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TouchControls|Tuning")
	float JoystickRadius;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "TouchControls|Tuning")
	float CameraSwipeSensitivity;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TouchControls|State")
	bool bIsJoystickActive;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TouchControls|State")
	FVector2D JoystickCenterScreenPos;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TouchControls|State")
	FVector2D JoystickThumbOffset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TouchControls|State")
	bool bInteractionButtonVisible;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TouchControls|State")
	FText ContextualInteractionText;

protected:
	UPROPERTY(Transient)
	TObjectPtr<APlayerCharacter> PlayerCharacter;

	int32 JoystickFingerIndex;
	int32 CameraSwipeFingerIndex;
	FVector2D LastCameraTouchPos;
};
