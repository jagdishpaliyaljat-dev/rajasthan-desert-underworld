// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanUIManagerSubsystem.h"
#include "UI/RajasthanNotificationWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

URajasthanUIManagerSubsystem::URajasthanUIManagerSubsystem()
	: CurrentUIMode(ERajasthanUIMode::MainMenu)
	, PreviousUIMode(ERajasthanUIMode::None)
{
}

void URajasthanUIManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTemp, Log, TEXT("URajasthanUIManagerSubsystem initialized"));
}

void URajasthanUIManagerSubsystem::Deinitialize()
{
	ClearAllModals();
	Super::Deinitialize();
}

void URajasthanUIManagerSubsystem::SetUIMode(ERajasthanUIMode NewMode)
{
	if (CurrentUIMode == NewMode)
	{
		return;
	}

	PreviousUIMode = CurrentUIMode;
	CurrentUIMode = NewMode;

	UpdateInputModeForState(CurrentUIMode);
	OnUIModeChangedEx.Broadcast(CurrentUIMode, PreviousUIMode);

	UE_LOG(LogTemp, Log, TEXT("UI Mode transitioned from %d to %d"), 
		static_cast<uint8>(PreviousUIMode), static_cast<uint8>(CurrentUIMode));
}

void URajasthanUIManagerSubsystem::PushModalWidget(URajasthanUserWidget* ModalWidget)
{
	if (!ModalWidget)
	{
		return;
	}

	ModalStack.Push(ModalWidget);
	ModalWidget->AddToViewport(100 + ModalStack.Num());
	ModalWidget->OnScreenOpened();

	if (ModalWidget->bPausesGameWhileActive)
	{
		if (UWorld* World = GetWorld())
		{
			UGameplayStatics::SetGamePaused(World, true);
		}
	}

	UpdateInputModeForState(CurrentUIMode);
}

URajasthanUserWidget* URajasthanUIManagerSubsystem::PopModalWidget()
{
	if (ModalStack.Num() == 0)
	{
		return nullptr;
	}

	URajasthanUserWidget* TopWidget = ModalStack.Pop();
	if (TopWidget)
	{
		TopWidget->OnScreenClosed();
		TopWidget->RemoveFromParent();

		if (TopWidget->bPausesGameWhileActive)
		{
			// Check if remaining widgets still require pause
			bool bStillNeedsPause = false;
			for (const auto& Widget : ModalStack)
			{
				if (Widget && Widget->bPausesGameWhileActive)
				{
					bStillNeedsPause = true;
					break;
				}
			}
			if (!bStillNeedsPause)
			{
				if (UWorld* World = GetWorld())
				{
					UGameplayStatics::SetGamePaused(World, false);
				}
			}
		}
	}

	UpdateInputModeForState(CurrentUIMode);
	return TopWidget;
}

void URajasthanUIManagerSubsystem::ClearAllModals()
{
	while (ModalStack.Num() > 0)
	{
		PopModalWidget();
	}

	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::SetGamePaused(World, false);
	}
}

void URajasthanUIManagerSubsystem::ShowNotification(FText Title, FText Message, int32 Severity, float Duration)
{
	if (ActiveNotificationWidget)
	{
		ActiveNotificationWidget->ShowNotification(Title, Message, static_cast<ERajasthanNotificationSeverity>(Severity), Duration);
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Rajasthan Notification: [%s] %s (Severity %d)"), *Title.ToString(), *Message.ToString(), Severity);
	}
}

void URajasthanUIManagerSubsystem::TogglePauseMenu()
{
	if (CurrentUIMode == ERajasthanUIMode::PauseMenu)
	{
		SetUIMode(ERajasthanUIMode::GameplayHUD);
	}
	else if (CurrentUIMode == ERajasthanUIMode::GameplayHUD || CurrentUIMode == ERajasthanUIMode::InVehicleHUD)
	{
		SetUIMode(ERajasthanUIMode::PauseMenu);
	}
}

void URajasthanUIManagerSubsystem::ToggleSmartphone()
{
	if (CurrentUIMode == ERajasthanUIMode::Smartphone)
	{
		SetUIMode(ERajasthanUIMode::GameplayHUD);
	}
	else if (CurrentUIMode == ERajasthanUIMode::GameplayHUD || CurrentUIMode == ERajasthanUIMode::InVehicleHUD)
	{
		SetUIMode(ERajasthanUIMode::Smartphone);
	}
}

void URajasthanUIManagerSubsystem::ToggleWorldMap()
{
	if (CurrentUIMode == ERajasthanUIMode::WorldMap)
	{
		SetUIMode(ERajasthanUIMode::GameplayHUD);
	}
	else if (CurrentUIMode == ERajasthanUIMode::GameplayHUD || CurrentUIMode == ERajasthanUIMode::InVehicleHUD)
	{
		SetUIMode(ERajasthanUIMode::WorldMap);
	}
}

void URajasthanUIManagerSubsystem::UpdateInputModeForState(ERajasthanUIMode Mode)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	APlayerController* PC = World->GetFirstPlayerController();
	if (!PC)
	{
		return;
	}

	switch (Mode)
	{
	case ERajasthanUIMode::GameplayHUD:
	case ERajasthanUIMode::InVehicleHUD:
	{
		FInputModeGameOnly GameOnly;
		PC->SetInputMode(GameOnly);
		PC->bShowMouseCursor = false;
		break;
	}
	case ERajasthanUIMode::MainMenu:
	case ERajasthanUIMode::LoadingScreen:
	case ERajasthanUIMode::Settings:
	case ERajasthanUIMode::Garage:
	case ERajasthanUIMode::WorldMap:
	{
		FInputModeUIOnly UIOnly;
		PC->SetInputMode(UIOnly);
		PC->bShowMouseCursor = true;
		break;
	}
	case ERajasthanUIMode::Smartphone:
	case ERajasthanUIMode::PauseMenu:
	{
		FInputModeGameAndUI GameAndUI;
		GameAndUI.SetHideCursorDuringCapture(false);
		PC->SetInputMode(GameAndUI);
		PC->bShowMouseCursor = true;
		break;
	}
	default:
		break;
	}
}
