// Copyright Epic Games, Inc. All Rights Reserved.

#include "Missions/RajasthanMissionSubsystem.h"

void URajasthanMissionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTemp, Log, TEXT("RajasthanMissionSubsystem: Quest engine ready."));
}

bool URajasthanMissionSubsystem::StartMission(FName MissionID, FText Title, FText InitialObjective)
{
	if (HasActiveMission() || MissionID == NAME_None)
	{
		return false;
	}

	ActiveMissionID = MissionID;
	ActiveMissionTitle = Title;
	CurrentObjective = InitialObjective;

	OnMissionStarted.Broadcast(ActiveMissionID, ActiveMissionTitle);
	OnMissionObjectiveUpdated.Broadcast(ActiveMissionID, CurrentObjective);
	UE_LOG(LogTemp, Log, TEXT("Started Mission: %s (%s)"), *MissionID.ToString(), *Title.ToString());
	return true;
}

void URajasthanMissionSubsystem::UpdateObjective(FText NewObjective)
{
	if (HasActiveMission())
	{
		CurrentObjective = NewObjective;
		OnMissionObjectiveUpdated.Broadcast(ActiveMissionID, CurrentObjective);
	}
}

void URajasthanMissionSubsystem::CompleteMission(bool bSuccess)
{
	if (!HasActiveMission())
	{
		return;
	}

	const FName FinishedID = ActiveMissionID;
	if (bSuccess)
	{
		CompletedMissions.AddUnique(FinishedID);
	}

	ActiveMissionID = NAME_None;
	ActiveMissionTitle = FText::GetEmpty();
	CurrentObjective = FText::GetEmpty();

	OnMissionCompleted.Broadcast(FinishedID, bSuccess);
	UE_LOG(LogTemp, Log, TEXT("Finished Mission %s with result: %s"), *FinishedID.ToString(), bSuccess ? TEXT("SUCCESS") : TEXT("FAILED"));
}
