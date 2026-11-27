// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficSignalManager.h"
#include "Traffic/RajasthanRoadNetworkManager.h"

URajasthanTrafficSignalManager::URajasthanTrafficSignalManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.25f; // 4Hz tick is more than sufficient for traffic light cycles
}

void URajasthanTrafficSignalManager::BeginPlay()
{
	Super::BeginPlay();
}

void URajasthanTrafficSignalManager::SetRoadNetwork(URajasthanRoadNetworkManager* InRoadNetwork)
{
	RoadNetwork = InRoadNetwork;
	IntersectionStates.Empty();

	if (RoadNetwork)
	{
		for (const FRajasthanIntersectionData& Inter : RoadNetwork->GetAllIntersections())
		{
			FIntersectionRuntimeState State;
			State.CurrentPhase = 0;
			State.ElapsedTime = 0.0f;
			State.PhaseColor = ERajasthanSignalColor::Green;
			State.bPreempted = false;
			State.PreemptTimer = 0.0f;
			State.PreemptPrioritySegment = INDEX_NONE;
			IntersectionStates.Add(Inter.IntersectionID, State);
		}
	}
}

void URajasthanTrafficSignalManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!RoadNetwork)
	{
		return;
	}

	for (const FRajasthanIntersectionData& Inter : RoadNetwork->GetAllIntersections())
	{
		if (!Inter.bHasTrafficLight)
		{
			continue;
		}

		if (FRajasthanIntersectionData* MutableInter = RoadNetwork->GetIntersectionMutable(Inter.IntersectionID))
		{
			FIntersectionRuntimeState& State = IntersectionStates.FindOrAdd(Inter.IntersectionID);
			UpdateIntersectionCycle(Inter.IntersectionID, *MutableInter, State, DeltaTime);
		}
	}
}

void URajasthanTrafficSignalManager::UpdateIntersectionCycle(int32 IntersectionID, FRajasthanIntersectionData& Data, FIntersectionRuntimeState& State, float DeltaTime)
{
	if (State.bPreempted)
	{
		State.PreemptTimer -= DeltaTime;
		if (State.PreemptTimer <= 0.0f)
		{
			ClearEmergencyPreemption(IntersectionID);
		}
		return;
	}

	State.ElapsedTime += DeltaTime;

	// Total cycle: Green -> Yellow -> Red (All-Red clearance)
	const float GreenDuration = Data.GreenPhaseDurationSec;
	const float YellowDuration = Data.YellowPhaseDurationSec;

	if (State.PhaseColor == ERajasthanSignalColor::Green)
	{
		if (State.ElapsedTime >= GreenDuration)
		{
			State.PhaseColor = ERajasthanSignalColor::Yellow;
			State.ElapsedTime = 0.0f;
			OnSignalStateChanged.Broadcast(IntersectionID, State.CurrentPhase, State.PhaseColor);
		}
	}
	else if (State.PhaseColor == ERajasthanSignalColor::Yellow)
	{
		if (State.ElapsedTime >= YellowDuration)
		{
			// Switch to next phase
			State.PhaseColor = ERajasthanSignalColor::Green;
			State.ElapsedTime = 0.0f;
			const int32 TotalIncoming = FMath::Max(1, Data.IncomingSegmentIDs.Num());
			State.CurrentPhase = (State.CurrentPhase + 1) % TotalIncoming;
			Data.ActiveGreenPhaseIndex = State.CurrentPhase;
			OnSignalStateChanged.Broadcast(IntersectionID, State.CurrentPhase, State.PhaseColor);
		}
	}
}

ERajasthanSignalColor URajasthanTrafficSignalManager::GetSignalColorForLane(int32 LaneID, int32 IntersectionID) const
{
	if (!RoadNetwork)
	{
		return ERajasthanSignalColor::Green;
	}

	const FIntersectionRuntimeState* State = IntersectionStates.Find(IntersectionID);
	if (!State)
	{
		return ERajasthanSignalColor::Green;
	}

	FRajasthanLaneData Lane;
	if (!RoadNetwork->GetLaneData(LaneID, Lane))
	{
		return ERajasthanSignalColor::Green;
	}

	// Check emergency preemption priority
	if (State->bPreempted)
	{
		return (Lane.ParentSegmentID == State->PreemptPrioritySegment) ? ERajasthanSignalColor::Green : ERajasthanSignalColor::Red;
	}

	// Look up intersection incoming segments
	for (const FRajasthanIntersectionData& Inter : RoadNetwork->GetAllIntersections())
	{
		if (Inter.IntersectionID == IntersectionID)
		{
			if (Inter.IncomingSegmentIDs.IsValidIndex(State->CurrentPhase))
			{
				const int32 ActiveSegmentID = Inter.IncomingSegmentIDs[State->CurrentPhase];
				if (Lane.ParentSegmentID == ActiveSegmentID)
				{
					return State->PhaseColor;
				}
				else
				{
					return ERajasthanSignalColor::Red;
				}
			}
			break;
		}
	}

	return ERajasthanSignalColor::Red;
}

bool URajasthanTrafficSignalManager::GetStopLineForLane(int32 LaneID, int32 IntersectionID, FVector& OutStopLineLocation) const
{
	if (!RoadNetwork)
	{
		return false;
	}

	FRajasthanLaneData Lane;
	if (!RoadNetwork->GetLaneData(LaneID, Lane) || Lane.CenterlineWaypoints.Num() == 0)
	{
		return false;
	}

	// Stop line is positioned at the final waypoint of the incoming lane before the intersection
	OutStopLineLocation = Lane.CenterlineWaypoints.Last();
	return true;
}

void URajasthanTrafficSignalManager::PreemptIntersectionForEmergency(int32 IntersectionID, int32 PriorityIncomingSegmentID, float PreemptDurationSec)
{
	FIntersectionRuntimeState& State = IntersectionStates.FindOrAdd(IntersectionID);
	State.bPreempted = true;
	State.PreemptPrioritySegment = PriorityIncomingSegmentID;
	State.PreemptTimer = PreemptDurationSec;
	State.PhaseColor = ERajasthanSignalColor::Green;

	OnSignalStateChanged.Broadcast(IntersectionID, -1, ERajasthanSignalColor::Green);
}

void URajasthanTrafficSignalManager::ClearEmergencyPreemption(int32 IntersectionID)
{
	if (FIntersectionRuntimeState* State = IntersectionStates.Find(IntersectionID))
	{
		State->bPreempted = false;
		State->PreemptTimer = 0.0f;
		State->PreemptPrioritySegment = INDEX_NONE;
		State->PhaseColor = ERajasthanSignalColor::Green;
		State->ElapsedTime = 0.0f;
		OnSignalStateChanged.Broadcast(IntersectionID, State->CurrentPhase, State->PhaseColor);
	}
}
