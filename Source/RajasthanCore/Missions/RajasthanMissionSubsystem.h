// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RajasthanMissionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMissionStarted, FName, MissionID, FText, MissionTitle);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMissionObjectiveUpdated, FName, MissionID, FText, ObjectiveDescription);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMissionCompleted, FName, MissionID, bool, bSuccess);

/**
 * GameInstance Subsystem managing open-world story quests, cartel contracts, and underworld heists
 */
UCLASS()
class RAJASTHANCORE_API URajasthanMissionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "Missions")
	bool StartMission(FName MissionID, FText Title, FText InitialObjective);

	UFUNCTION(BlueprintCallable, Category = "Missions")
	void UpdateObjective(FText NewObjective);

	UFUNCTION(BlueprintCallable, Category = "Missions")
	void CompleteMission(bool bSuccess);

	UFUNCTION(BlueprintPure, Category = "Missions")
	bool HasActiveMission() const { return ActiveMissionID != NAME_None; }

	UFUNCTION(BlueprintPure, Category = "Missions")
	FName GetActiveMissionID() const { return ActiveMissionID; }

	UPROPERTY(BlueprintAssignable, Category = "Missions|Events")
	FOnMissionStarted OnMissionStarted;

	UPROPERTY(BlueprintAssignable, Category = "Missions|Events")
	FOnMissionObjectiveUpdated OnMissionObjectiveUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Missions|Events")
	FOnMissionCompleted OnMissionCompleted;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missions")
	FName ActiveMissionID = NAME_None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missions")
	FText ActiveMissionTitle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missions")
	FText CurrentObjective;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missions")
	TArray<FName> CompletedMissions;
};
