// Copyright Epic Games, Inc. All Rights Reserved.

#include "Settings/RajasthanGameUserSettings.h"
#include "HAL/IConsoleManager.h"

URajasthanGameUserSettings::URajasthanGameUserSettings()
{
	ActiveDeviceTier = ERajasthanDeviceTier::Android_Mid;
}

URajasthanGameUserSettings* URajasthanGameUserSettings::GetRajasthanGameUserSettings()
{
	return Cast<URajasthanGameUserSettings>(UGameUserSettings::GetGameUserSettings());
}

void URajasthanGameUserSettings::ApplyDevicePreset(ERajasthanDeviceTier TargetTier)
{
	ActiveDeviceTier = TargetTier;

	switch (TargetTier)
	{
	case ERajasthanDeviceTier::Android_Low:
		// Target: Low-end mobile SoC (e.g. Helio G99 / Snapdragon 680)
		SetOverallScalabilityLevel(0); // Low
		SetResolutionScaleValueEx(65.0f); // 720p equivalent
		SetFrameRateLimit(30.0f);
		SetViewDistanceQuality(0);
		SetAntiAliasingQuality(1); // FXAA
		SetShadowQuality(0);
		SetGlobalIlluminationQuality(0);
		SetReflectionQuality(0);
		SetPostProcessingQuality(0);
		SetTextureQuality(0);
		SetVisualEffectQuality(0);
		SetFoliageQuality(0);
		SetShadingQuality(0);
		break;

	case ERajasthanDeviceTier::Android_Mid:
		// Target: Mid-range mobile SoC (e.g. Snapdragon 778G / Dimensity 7200)
		SetOverallScalabilityLevel(1); // Medium
		SetResolutionScaleValueEx(80.0f);
		SetFrameRateLimit(45.0f);
		SetViewDistanceQuality(1);
		SetAntiAliasingQuality(2); // TAA
		SetShadowQuality(1);
		SetGlobalIlluminationQuality(0);
		SetReflectionQuality(1);
		SetPostProcessingQuality(1);
		SetTextureQuality(1);
		SetVisualEffectQuality(1);
		SetFoliageQuality(1);
		SetShadingQuality(1);
		break;

	case ERajasthanDeviceTier::Android_High:
		// Target: Flagship mobile SoC (e.g. Snapdragon 8 Gen 2/3 / Dimensity 9300)
		SetOverallScalabilityLevel(2); // High
		SetResolutionScaleValueEx(100.0f);
		SetFrameRateLimit(60.0f);
		SetViewDistanceQuality(2);
		SetAntiAliasingQuality(2);
		SetShadowQuality(2);
		SetGlobalIlluminationQuality(1);
		SetReflectionQuality(2);
		SetPostProcessingQuality(2);
		SetTextureQuality(2);
		SetVisualEffectQuality(2);
		SetFoliageQuality(2);
		SetShadingQuality(2);
		break;

	case ERajasthanDeviceTier::PC_High:
		// Target: Mid/High PC (GTX 1660 / RTX 3060)
		SetOverallScalabilityLevel(3); // Epic
		SetResolutionScaleValueEx(100.0f);
		SetFrameRateLimit(0.0f); // Uncapped
		SetViewDistanceQuality(3);
		SetAntiAliasingQuality(3); // TSR
		SetShadowQuality(3);
		SetGlobalIlluminationQuality(2); // Software Lumen
		SetReflectionQuality(2);
		SetPostProcessingQuality(3);
		SetTextureQuality(3);
		SetVisualEffectQuality(3);
		SetFoliageQuality(3);
		SetShadingQuality(3);
		break;

	case ERajasthanDeviceTier::PC_Cinematic:
		// Target: Enthusiast PC (RTX 4070+)
		SetOverallScalabilityLevel(4); // Cinematic
		SetResolutionScaleValueEx(100.0f);
		SetFrameRateLimit(0.0f);
		SetViewDistanceQuality(4);
		SetAntiAliasingQuality(4); // TSR High
		SetShadowQuality(4);      // Virtual Shadow Maps
		SetGlobalIlluminationQuality(4); // Hardware Lumen Raytracing
		SetReflectionQuality(4);
		SetPostProcessingQuality(4);
		SetTextureQuality(4);
		SetVisualEffectQuality(4);
		SetFoliageQuality(4);
		SetShadingQuality(4);
		break;
	}

	ApplySettings(false);
}
