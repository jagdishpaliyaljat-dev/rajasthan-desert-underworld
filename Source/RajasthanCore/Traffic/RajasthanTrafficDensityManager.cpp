// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficDensityManager.h"

URajasthanTrafficDensityManager::URajasthanTrafficDensityManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.5f; // 2Hz performance check
}

void URajasthanTrafficDensityManager::BeginPlay()
{
	Super::BeginPlay();
	CurrentDensityLevel = UserPreferredDensity;
}

void URajasthanTrafficDensityManager::SetDensityLevel(ERajasthanTrafficDensityLevel InLevel)
{
	UserPreferredDensity = InLevel;
	CurrentDensityLevel = InLevel;
	OnDensityLevelChanged.Broadcast(CurrentDensityLevel, GetTargetVehicleCount());
}

int32 URajasthanTrafficDensityManager::GetTargetVehicleCount() const
{
	switch (CurrentDensityLevel)
	{
	case ERajasthanTrafficDensityLevel::VeryLow:
		return 8;  // Low-end Android (2GB - 3GB RAM)
	case ERajasthanTrafficDensityLevel::Low:
		return 18; // Budget Android (4GB RAM)
	case ERajasthanTrafficDensityLevel::Medium:
		return 32; // Balanced Android (6GB - 8GB RAM)
	case ERajasthanTrafficDensityLevel::High:
		return 52; // Flagship Android (12GB RAM)
	case ERajasthanTrafficDensityLevel::Ultra:
		return 85; // High-end PC / Tablet
	default:
		return 25;
	}
}

float URajasthanTrafficDensityManager::GetDespawnRadiusMeters() const
{
	switch (CurrentDensityLevel)
	{
	case ERajasthanTrafficDensityLevel::VeryLow:
		return 160.0f;
	case ERajasthanTrafficDensityLevel::Low:
		return 180.0f;
	case ERajasthanTrafficDensityLevel::Medium:
		return 220.0f;
	case ERajasthanTrafficDensityLevel::High:
		return 260.0f;
	case ERajasthanTrafficDensityLevel::Ultra:
		return 320.0f;
	default:
		return 200.0f;
	}
}

void URajasthanTrafficDensityManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bAdaptiveThrottling && DeltaTime > 0.0f)
	{
		const float InstantFPS = 1.0f / DeltaTime;
		RollingAverageFPS = FMath::Lerp(RollingAverageFPS, InstantFPS, 0.15f);
		EvaluatePerformanceThrottle(DeltaTime);
	}
}

void URajasthanTrafficDensityManager::EvaluatePerformanceThrottle(float DeltaTime)
{
	// If FPS drops below 28 FPS consistently for > 2.5 seconds on Android
	if (RollingAverageFPS < 28.0f)
	{
		LowFPSTimer += DeltaTime;
		HighFPSTimer = 0.0f;
		if (LowFPSTimer >= 2.5f)
		{
			StepDownDensity();
			LowFPSTimer = 0.0f;
		}
	}
	// If FPS is comfortably high (> 54 FPS) and below user's preferred preset
	else if (RollingAverageFPS > 54.0f && CurrentDensityLevel < UserPreferredDensity)
	{
		HighFPSTimer += DeltaTime;
		LowFPSTimer = 0.0f;
		if (HighFPSTimer >= 8.0f)
		{
			StepUpDensity();
			HighFPSTimer = 0.0f;
		}
	}
	else
	{
		LowFPSTimer = 0.0f;
		HighFPSTimer = 0.0f;
	}
}

void URajasthanTrafficDensityManager::StepDownDensity()
{
	if (CurrentDensityLevel > ERajasthanTrafficDensityLevel::VeryLow)
	{
		const uint8 CurrentIndex = static_cast<uint8>(CurrentDensityLevel);
		CurrentDensityLevel = static_cast<ERajasthanTrafficDensityLevel>(CurrentIndex - 1);
		OnDensityLevelChanged.Broadcast(CurrentDensityLevel, GetTargetVehicleCount());
	}
}

void URajasthanTrafficDensityManager::StepUpDensity()
{
	if (CurrentDensityLevel < UserPreferredDensity)
	{
		const uint8 CurrentIndex = static_cast<uint8>(CurrentDensityLevel);
		CurrentDensityLevel = static_cast<ERajasthanTrafficDensityLevel>(CurrentIndex + 1);
		OnDensityLevelChanged.Broadcast(CurrentDensityLevel, GetTargetVehicleCount());
	}
}
