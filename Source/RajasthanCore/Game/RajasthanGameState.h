// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "RajasthanGameState.generated.h"

UENUM(BlueprintType)
enum class ERajasthanWeatherState : uint8
{
	ClearDay UMETA(DisplayName = "Clear Desert Sun"),
	ScorchingHeatHaze UMETA(DisplayName = "Extreme Heat Haze"),
	DustStorm UMETA(DisplayName = "Thar Dust / Sandstorm"),
	ClearNight UMETA(DisplayName = "Starry Desert Night"),
	MonsoonLight UMETA(DisplayName = "Rare Monsoon Shower")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeatherChanged, ERajasthanWeatherState, NewWeather);

/**
 * GameState managing time-of-day, weather, and world simulation in Rajasthan
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ARajasthanGameState();

	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Simulation|Time")
	float TimeOfDayHours; // 0.0 to 24.0

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Simulation|Time")
	float DayNightCycleRate; // Hours per real-time minute

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "World Simulation|Weather")
	ERajasthanWeatherState CurrentWeather;

	UFUNCTION(BlueprintCallable, Category = "World Simulation|Weather")
	void SetWeather(ERajasthanWeatherState NewWeather);

	UPROPERTY(BlueprintAssignable, Category = "World Simulation|Events")
	FOnWeatherChanged OnWeatherChanged;
};
