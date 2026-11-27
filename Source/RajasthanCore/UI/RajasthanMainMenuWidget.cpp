// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanMainMenuWidget.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "Game/RajasthanGameInstance.h"
#include "Kismet/GameplayStatics.h"

URajasthanMainMenuWidget::URajasthanMainMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bRequiresCursor = true;
	bPausesGameWhileActive = false;
}

void URajasthanMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	bSaveGameAvailable = HasExistingSaveGame();
}

bool URajasthanMainMenuWidget::HasExistingSaveGame() const
{
	return UGameplayStatics::DoesSaveGameExist(TEXT("AutoSave"), 0);
}

void URajasthanMainMenuWidget::OnNewGameClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(2);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::LoadingScreen);
		}
	}

	UGameplayStatics::OpenLevel(this, StartingLevelName);
}

void URajasthanMainMenuWidget::OnContinueClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(2);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanGameInstance* RajGI = Cast<URajasthanGameInstance>(GI))
		{
			RajGI->LoadGameAsync(TEXT("AutoSave"));
		}

		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::LoadingScreen);
		}
	}

	UGameplayStatics::OpenLevel(this, StartingLevelName);
}

void URajasthanMainMenuWidget::OnStoryModeClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(1);
}

void URajasthanMainMenuWidget::OnSettingsClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(1);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::Settings);
		}
	}
}

void URajasthanMainMenuWidget::OnGarageClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(1);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::Garage);
		}
	}
}

void URajasthanMainMenuWidget::OnExtrasClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
}

void URajasthanMainMenuWidget::OnCreditsClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
}

void URajasthanMainMenuWidget::OnExitGameClicked()
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
