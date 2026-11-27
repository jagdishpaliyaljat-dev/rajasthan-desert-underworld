// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "Settings/RajasthanGameUserSettings.h"
#include "RajasthanSettingsWidget.generated.h"

/**
 * AAA Production Settings Menu with persistent hardware scalability profiles
 */
UCLASS()
class RAJASTHANCORE_API URajasthanSettingsWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanSettingsWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	// Graphics Configuration
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetGraphicsPreset(int32 PresetIndex); // 0: Low, 1: Medium, 2: High, 3: Ultra

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetFrameRateLimit(int32 MaxFPS);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetVSyncEnabled(bool bEnabled);

	// Audio Configuration
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetMasterVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetMusicVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetSFXVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetDialogueVolume(float Volume);

	// Controls & Mobile Configuration
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetTouchSensitivity(float Sensitivity);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetVirtualJoysticksEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void SetHapticFeedbackEnabled(bool bEnabled);

	// Persistence Actions
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void ApplyAndSaveSettings();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void ResetToDefaults();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Settings")
	void OnBackClicked();

	// Active State Properties
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	int32 ActiveGraphicsPreset = 2;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	int32 ActiveTargetFPS = 60;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	bool bVSync = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	float MasterVolume = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	float MusicVolume = 0.8f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	float SFXVolume = 0.9f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	float DialogueVolume = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	float TouchSensitivity = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	bool bVirtualJoysticks = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	bool bHaptics = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Settings")
	FString ActiveLanguage = TEXT("Hindi / English (Bilingual)");
};
