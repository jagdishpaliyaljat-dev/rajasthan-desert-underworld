// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanTouchControlsWidget.h"
#include "Player/PlayerCharacter.h"
#include "Player/MobileInputComponent.h"
#include "Kismet/GameplayStatics.h"

URajasthanTouchControlsWidget::URajasthanTouchControlsWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, JoystickRadius(120.0f)
	, CameraSwipeSensitivity(0.65f)
	, bIsJoystickActive(false)
	, JoystickCenterScreenPos(FVector2D::ZeroVector)
	, JoystickThumbOffset(FVector2D::ZeroVector)
	, bInteractionButtonVisible(false)
	, PlayerCharacter(nullptr)
	, JoystickFingerIndex(INDEX_NONE)
	, CameraSwipeFingerIndex(INDEX_NONE)
	, LastCameraTouchPos(FVector2D::ZeroVector)
{
	bIsFocusable = true;
}

void URajasthanTouchControlsWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
}

FReply URajasthanTouchControlsWidget::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InTouchEvent)
{
	const FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InTouchEvent.GetScreenSpacePosition());
	const FVector2D ScreenSize = InGeometry.GetLocalSize();
	const int32 FingerIndex = InTouchEvent.GetPointerIndex();

	// Left half of screen = Dynamic Virtual Joystick
	if (LocalTouchPos.X < ScreenSize.X * 0.45f)
	{
		if (JoystickFingerIndex == INDEX_NONE)
		{
			JoystickFingerIndex = FingerIndex;
			bIsJoystickActive = true;
			JoystickCenterScreenPos = LocalTouchPos;
			JoystickThumbOffset = FVector2D::ZeroVector;
			return FReply::Handled().CaptureMouse(TakeWidget());
		}
	}
	// Right half of screen (not on action buttons) = Camera Swipe
	else if (LocalTouchPos.X > ScreenSize.X * 0.50f && LocalTouchPos.Y < ScreenSize.Y * 0.70f)
	{
		if (CameraSwipeFingerIndex == INDEX_NONE)
		{
			CameraSwipeFingerIndex = FingerIndex;
			LastCameraTouchPos = LocalTouchPos;
			return FReply::Handled();
		}
	}

	return Super::NativeOnTouchStarted(InGeometry, InTouchEvent);
}

FReply URajasthanTouchControlsWidget::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InTouchEvent)
{
	const FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InTouchEvent.GetScreenSpacePosition());
	const int32 FingerIndex = InTouchEvent.GetPointerIndex();

	if (FingerIndex == JoystickFingerIndex && bIsJoystickActive)
	{
		FVector2D RawOffset = LocalTouchPos - JoystickCenterScreenPos;
		if (RawOffset.Size() > JoystickRadius)
		{
			RawOffset = RawOffset.GetSafeNormal() * JoystickRadius;
		}
		JoystickThumbOffset = RawOffset;

		if (PlayerCharacter && PlayerCharacter->MobileInputComp)
		{
			// Convert Y so upwards is positive movement forward
			FVector2D InputDelta(RawOffset.X, -RawOffset.Y);
			PlayerCharacter->MobileInputComp->ProcessJoystickInput(InputDelta, JoystickRadius);
		}
		return FReply::Handled();
	}
	else if (FingerIndex == CameraSwipeFingerIndex)
	{
		const FVector2D Delta = LocalTouchPos - LastCameraTouchPos;
		LastCameraTouchPos = LocalTouchPos;

		if (PlayerCharacter && PlayerCharacter->MobileInputComp)
		{
			PlayerCharacter->MobileInputComp->ProcessCameraSwipe(Delta * CameraSwipeSensitivity);
		}
		return FReply::Handled();
	}

	return Super::NativeOnTouchMoved(InGeometry, InTouchEvent);
}

FReply URajasthanTouchControlsWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InTouchEvent)
{
	const int32 FingerIndex = InTouchEvent.GetPointerIndex();

	if (FingerIndex == JoystickFingerIndex)
	{
		JoystickFingerIndex = INDEX_NONE;
		bIsJoystickActive = false;
		JoystickThumbOffset = FVector2D::ZeroVector;

		if (PlayerCharacter && PlayerCharacter->MobileInputComp)
		{
			PlayerCharacter->MobileInputComp->ReleaseJoystick();
		}
		return FReply::Handled().ReleaseMouseCapture();
	}
	else if (FingerIndex == CameraSwipeFingerIndex)
	{
		CameraSwipeFingerIndex = INDEX_NONE;
		return FReply::Handled();
	}

	return Super::NativeOnTouchEnded(InGeometry, InTouchEvent);
}

void URajasthanTouchControlsWidget::OnJumpButtonPressed()
{
	if (PlayerCharacter)
	{
		PlayerCharacter->HandleMobileActionJump();
	}
}

void URajasthanTouchControlsWidget::OnCrouchButtonPressed()
{
	if (PlayerCharacter)
	{
		PlayerCharacter->HandleMobileActionCrouch();
	}
}

void URajasthanTouchControlsWidget::OnInteractButtonPressed()
{
	if (PlayerCharacter)
	{
		PlayerCharacter->HandleMobileActionInteract();
	}
}

void URajasthanTouchControlsWidget::OnAttackButtonPressed()
{
	if (PlayerCharacter)
	{
		PlayerCharacter->HandleMobileActionAttack();
	}
}

void URajasthanTouchControlsWidget::SetInteractionPrompt(bool bVisible, const FText& PromptText)
{
	bInteractionButtonVisible = bVisible;
	ContextualInteractionText = PromptText;
}
