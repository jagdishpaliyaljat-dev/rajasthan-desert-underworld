// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanPauseMenuWidget.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "Game/RajasthanGameInstance.h"
#include "Kismet/GameplayStatics.h"

URajasthanPauseMenuWidget::URajasthanPauseMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bPausesGameWhileActive = true;
	bRequiresCursor = true;
}

void URajasthanPauseMenuWidget::OnResumeClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(1);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::GameplayHUD);
		}
	}
}

void URajasthanPauseMenuWidget::OnMapClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::WorldMap);
		}
	}
}

void URajasthanPauseMenuWidget::OnMissionsClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
}

void URajasthanPauseMenuWidget::OnCharacterClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
}

void URajasthanPauseMenuWidget::OnInventoryClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
}

void URajasthanPauseMenuWidget::OnVehiclesClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::Garage);
		}
	}
}

void URajasthanPauseMenuWidget::OnStatisticsClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
}

void URajasthanPauseMenuWidget::OnSettingsClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::Settings);
		}
	}
}

void URajasthanPauseMenuWidget::OnSaveGameClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(2);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanGameInstance* RajGI = Cast<URajasthanGameInstance>(GI))
		{
			RajGI->SaveGameAsync(TEXT("AutoSave"));
		}

		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->ShowNotification(FText::FromString(TEXT("GAME SAVED")), FText::FromString(TEXT("Progress recorded successfully in Thar Desert Underworld.")), 1, 3.0f);
		}
	}
}

void URajasthanPauseMenuWidget::OnMainMenuClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(1);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::MainMenu);
		}
	}

	UGameplayStatics::OpenLevel(this, FName("L_MainMenu_Cinematic"));
}
