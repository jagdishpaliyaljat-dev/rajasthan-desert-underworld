// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanSettingsWidget.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "Settings/RajasthanGameUserSettings.h"
#include "Audio/RajasthanAudioSubsystem.h"

URajasthanSettingsWidget::URajasthanSettingsWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bPausesGameWhileActive = true;
	bRequiresCursor = true;
}

void URajasthanSettingsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (URajasthanGameUserSettings* UserSettings = URajasthanGameUserSettings::GetRajasthanGameUserSettings())
	{
		ActiveGraphicsPreset = static_cast<int32>(UserSettings->ActiveDeviceTier);
		TouchSensitivity = UserSettings->TouchSensitivity;
		bVirtualJoysticks = UserSettings->bEnableVirtualJoysticks;
		bHaptics = UserSettings->bHapticFeedbackEnabled;
	}
}

void URajasthanSettingsWidget::SetGraphicsPreset(int32 PresetIndex)
{
	ActiveGraphicsPreset = FMath::Clamp(PresetIndex, 0, 3);
	PlayUISound(ERajasthanUISoundType::TabSwitch);
}

void URajasthanSettingsWidget::SetFrameRateLimit(int32 MaxFPS)
{
	ActiveTargetFPS = MaxFPS;
}

void URajasthanSettingsWidget::SetVSyncEnabled(bool bEnabled)
{
	bVSync = bEnabled;
}

void URajasthanSettingsWidget::SetMasterVolume(float Volume)
{
	MasterVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
}

void URajasthanSettingsWidget::SetMusicVolume(float Volume)
{
	MusicVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
}

void URajasthanSettingsWidget::SetSFXVolume(float Volume)
{
	SFXVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
}

void URajasthanSettingsWidget::SetDialogueVolume(float Volume)
{
	DialogueVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
}

void URajasthanSettingsWidget::SetTouchSensitivity(float Sensitivity)
{
	TouchSensitivity = FMath::Clamp(Sensitivity, 0.2f, 3.0f);
}

void URajasthanSettingsWidget::SetVirtualJoysticksEnabled(bool bEnabled)
{
	bVirtualJoysticks = bEnabled;
}

void URajasthanSettingsWidget::SetHapticFeedbackEnabled(bool bEnabled)
{
	bHaptics = bEnabled;
}

void URajasthanSettingsWidget::ApplyAndSaveSettings()
{
	PlayUISound(ERajasthanUISoundType::SuccessTone);
	TriggerHapticFeedback(2);

	if (URajasthanGameUserSettings* UserSettings = URajasthanGameUserSettings::GetRajasthanGameUserSettings())
	{
		UserSettings->ApplyDevicePreset(static_cast<ERajasthanDeviceTier>(ActiveGraphicsPreset));
		UserSettings->TouchSensitivity = TouchSensitivity;
		UserSettings->bEnableVirtualJoysticks = bVirtualJoysticks;
		UserSettings->bHapticFeedbackEnabled = bHaptics;
		UserSettings->SetFrameRateLimit(ActiveTargetFPS);
		UserSettings->SetVSyncEnabled(bVSync);
		UserSettings->ApplySettings(true);
	}

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->ShowNotification(FText::FromString(TEXT("SETTINGS SAVED")), FText::FromString(TEXT("Graphics, audio and control preferences updated.")), 1, 3.0f);
		}
	}
}

void URajasthanSettingsWidget::ResetToDefaults()
{
	ActiveGraphicsPreset = 1;
	ActiveTargetFPS = 60;
	bVSync = true;
	MasterVolume = 1.0f;
	MusicVolume = 0.8f;
	SFXVolume = 0.9f;
	DialogueVolume = 1.0f;
	TouchSensitivity = 1.0f;
	bVirtualJoysticks = true;
	bHaptics = true;
	PlayUISound(ERajasthanUISoundType::WarningAlert);
}

void URajasthanSettingsWidget::OnBackClicked()
{
	PlayUISound(ERajasthanUISoundType::MenuClose);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(UIMgr->GetPreviousUIMode());
		}
	}
}
