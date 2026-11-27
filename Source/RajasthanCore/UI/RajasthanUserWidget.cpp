// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanUserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Audio/RajasthanAudioSubsystem.h"
#include "Settings/RajasthanGameUserSettings.h"

URajasthanUserWidget::URajasthanUserWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void URajasthanUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (bAutoApplySafeArea)
	{
		FMargin SafePadding = CalculateSafeAreaPadding();
		// Set padding logic or delegate to child canvas
	}

	PlayUISound(ERajasthanUISoundType::MenuOpen);
}

void URajasthanUserWidget::NativeDestruct()
{
	PlayUISound(ERajasthanUISoundType::MenuClose);
	Super::NativeDestruct();
}

void URajasthanUserWidget::OnScreenOpened_Implementation()
{
	// Native hook for screen open animations
}

void URajasthanUserWidget::OnScreenClosed_Implementation()
{
	// Native hook for cleanup
}

bool URajasthanUserWidget::HandleBackNavigation_Implementation()
{
	// Returns false if unhandled (allows subsystem to pop)
	return false;
}

void URajasthanUserWidget::PlayUISound(ERajasthanUISoundType SoundType)
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanAudioSubsystem* AudioSys = GI->GetSubsystem<URajasthanAudioSubsystem>())
		{
			// Dispatches to audio subsystem
		}
	}
}

void URajasthanUserWidget::TriggerHapticFeedback(int32 Intensity)
{
	if (URajasthanGameUserSettings* Settings = URajasthanGameUserSettings::GetRajasthanGameUserSettings())
	{
		if (!Settings->bHapticFeedbackEnabled)
		{
			return;
		}
	}

	if (APlayerController* PC = GetOwningPlayer())
	{
		// Fire force feedback or mobile vibration
		PC->PlayDynamicForceFeedback(FMath::Clamp(Intensity * 0.3f, 0.1f, 1.0f), 0.05f, true, true, true, true);
	}
}

FMargin URajasthanUserWidget::CalculateSafeAreaPadding() const
{
	FMargin Result(0.0f, 0.0f, 0.0f, 0.0f);
	FVector2D ViewportSize;
	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->GetViewportSize(ViewportSize);
		// On modern mobile devices, reserve 32dp left/right for camera cutouts / curved edges
		if (ViewportSize.X > 0.0f)
		{
			float MarginX = FMath::Min(ViewportSize.X * 0.035f, 48.0f);
			Result.Left = MarginX;
			Result.Right = MarginX;
			Result.Top = 8.0f;
			Result.Bottom = 8.0f;
		}
	}
	return Result;
}
