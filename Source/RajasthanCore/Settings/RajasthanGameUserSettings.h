// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "RajasthanGameUserSettings.generated.h"

UENUM(BlueprintType)
enum class ERajasthanDeviceTier : uint8
{
	Android_Low UMETA(DisplayName = "Android Low-End (Forward Shading, 720p, 30FPS)"),
	Android_Mid UMETA(DisplayName = "Android Mid-Range (Forward Shading, 1080p, 45FPS)"),
	Android_High UMETA(DisplayName = "Android Flagship (Vulkan Mobile HDR, 60FPS)"),
	PC_High UMETA(DisplayName = "PC High Quality (DirectX 12, Dynamic Shadows)"),
	PC_Cinematic UMETA(DisplayName = "PC Cinematic (Lumen + Nanite + Virtual Shadows)")
};

/**
 * Custom Game User Settings with tailored Mobile and PC Scalability Profiles
 */
UCLASS()
class RAJASTHANCORE_API URajasthanGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	URajasthanGameUserSettings();

	static URajasthanGameUserSettings* GetRajasthanGameUserSettings();

	/** Applies curated hardware scalability presets */
	UFUNCTION(BlueprintCallable, Category = "Settings|Scalability")
	void ApplyDevicePreset(ERajasthanDeviceTier TargetTier);

	UPROPERTY(config, EditAnywhere, BlueprintReadWrite, Category = "Settings|Mobile")
	bool bEnableVirtualJoysticks = true;

	UPROPERTY(config, EditAnywhere, BlueprintReadWrite, Category = "Settings|Mobile")
	float TouchSensitivity = 1.0f;

	UPROPERTY(config, EditAnywhere, BlueprintReadWrite, Category = "Settings|Mobile")
	bool bHapticFeedbackEnabled = true;

	UPROPERTY(config, EditAnywhere, BlueprintReadWrite, Category = "Settings|Graphics")
	ERajasthanDeviceTier ActiveDeviceTier;
};
