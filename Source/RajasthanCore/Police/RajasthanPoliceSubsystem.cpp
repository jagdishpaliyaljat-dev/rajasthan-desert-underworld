// Copyright Epic Games, Inc. All Rights Reserved.

#include "Police/RajasthanPoliceSubsystem.h"

URajasthanPoliceSubsystem::URajasthanPoliceSubsystem()
	: WantedLevel(0)
	, CurrentHeat(0.0f)
	, LastKnownCrimeLocation(FVector::ZeroVector)
{
}

void URajasthanPoliceSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTemp, Log, TEXT("RajasthanPoliceSubsystem: State Police dispatch operational."));
}

void URajasthanPoliceSubsystem::ReportCrime(float HeatAmount, const FVector& CrimeLocation)
{
	LastKnownCrimeLocation = CrimeLocation;
	CurrentHeat = FMath::Clamp(CurrentHeat + HeatAmount, 0.0f, 500.0f);
	UpdateWantedStars();
}

void URajasthanPoliceSubsystem::CoolDownHeat(float DeltaSeconds)
{
	if (CurrentHeat > 0.0f)
	{
		CurrentHeat = FMath::Clamp(CurrentHeat - (15.0f * DeltaSeconds), 0.0f, 500.0f);
		UpdateWantedStars();
	}
}

void URajasthanPoliceSubsystem::ClearWantedLevel()
{
	CurrentHeat = 0.0f;
	WantedLevel = 0;
	OnWantedLevelChanged.Broadcast(0);
}

void URajasthanPoliceSubsystem::UpdateWantedStars()
{
	int32 CalculatedLevel = 0;
	if (CurrentHeat >= 400.0f) CalculatedLevel = 5;
	else if (CurrentHeat >= 300.0f) CalculatedLevel = 4;
	else if (CurrentHeat >= 200.0f) CalculatedLevel = 3;
	else if (CurrentHeat >= 100.0f) CalculatedLevel = 2;
	else if (CurrentHeat > 0.0f)   CalculatedLevel = 1;

	if (CalculatedLevel != WantedLevel)
	{
		WantedLevel = CalculatedLevel;
		OnWantedLevelChanged.Broadcast(WantedLevel);
		UE_LOG(LogTemp, Warning, TEXT("Wanted Level updated: %d Stars!"), WantedLevel);
	}
}
