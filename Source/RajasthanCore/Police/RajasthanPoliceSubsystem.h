// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "RajasthanPoliceSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWantedLevelChanged, int32, NewWantedLevel);

/**
 * World Subsystem managing the Rajasthan Police Pursuit and Wanted Stars System
 */
UCLASS()
class RAJASTHANCORE_API URajasthanPoliceSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	URajasthanPoliceSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Reports a crime and calculates new wanted level based on accumulated heat */
	UFUNCTION(BlueprintCallable, Category = "Police|Wanted")
	void ReportCrime(float HeatAmount, const FVector& CrimeLocation);

	/** Reduces heat when evading the police search radius */
	UFUNCTION(BlueprintCallable, Category = "Police|Wanted")
	void CoolDownHeat(float DeltaSeconds);

	UFUNCTION(BlueprintCallable, Category = "Police|Wanted")
	void ClearWantedLevel();

	UFUNCTION(BlueprintPure, Category = "Police|Wanted")
	int32 GetWantedLevel() const { return WantedLevel; }

	UFUNCTION(BlueprintPure, Category = "Police|Wanted")
	float GetHeat() const { return CurrentHeat; }

	UPROPERTY(BlueprintAssignable, Category = "Police|Events")
	FOnWantedLevelChanged OnWantedLevelChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police")
	int32 WantedLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police")
	float CurrentHeat;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police")
	FVector LastKnownCrimeLocation;

	void UpdateWantedStars();
};
