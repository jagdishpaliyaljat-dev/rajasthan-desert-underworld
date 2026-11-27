// Copyright Epic Games, Inc. All Rights Reserved.

#include "Game/RajasthanGameState.h"

ARajasthanGameState::ARajasthanGameState()
	: TimeOfDayHours(12.0f)
	, DayNightCycleRate(0.5f) // 1 real-time minute = 0.5 game hours (48 min day/night)
	, CurrentWeather(ERajasthanWeatherState::ClearDay)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.5f; // Low frequency tick for mobile CPU efficiency
}

void ARajasthanGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Advance time of day
	TimeOfDayHours += (DayNightCycleRate / 60.0f) * DeltaSeconds;
	if (TimeOfDayHours >= 24.0f)
	{
		TimeOfDayHours -= 24.0f;
	}
}

void ARajasthanGameState::SetWeather(ERajasthanWeatherState NewWeather)
{
	if (CurrentWeather != NewWeather)
	{
		CurrentWeather = NewWeather;
		OnWeatherChanged.Broadcast(NewWeather);
	}
}
