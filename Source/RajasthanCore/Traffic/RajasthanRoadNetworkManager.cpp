// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanRoadNetworkManager.h"

URajasthanRoadNetworkManager::URajasthanRoadNetworkManager()
{
	InitializeJaipurNetwork();
}

void URajasthanRoadNetworkManager::InitializeJaipurNetwork()
{
	Nodes.Empty();
	Segments.Empty();
	Lanes.Empty();
	Intersections.Empty();

	// Coordinate Scale: 1 unit = 1 cm. Center (0,0) is Badi Chaupar (Hawa Mahal).
	// 0: Amer Fort North Gateway
	Nodes.Add(FRajasthanRoadNode{ 0, FVector(0.0f, 650000.0f, 15000.0f), { 1 }, 50.0f, 2, false });
	// 1: Jal Mahal Lakefront Promenade
	Nodes.Add(FRajasthanRoadNode{ 1, FVector(0.0f, 380000.0f, 2000.0f), { 0, 2 }, 60.0f, 4, false });
	// 2: Zorawar Singh Gate (North Entrance)
	Nodes.Add(FRajasthanRoadNode{ 2, FVector(0.0f, 180000.0f, 500.0f), { 1, 3 }, 40.0f, 2, false });
	// 3: Badi Chaupar (Hawa Mahal Intersection)
	Nodes.Add(FRajasthanRoadNode{ 3, FVector(0.0f, 0.0f, 0.0f), { 2, 4, 6 }, 30.0f, 4, false });
	// 4: Johari Bazaar Core (Jewelry Market)
	Nodes.Add(FRajasthanRoadNode{ 4, FVector(0.0f, -120000.0f, 0.0f), { 3, 5 }, 30.0f, 2, false });
	// 5: Sanganeri Gate (South Pink City Portal)
	Nodes.Add(FRajasthanRoadNode{ 5, FVector(0.0f, -220000.0f, 0.0f), { 4, 7, 9 }, 45.0f, 4, false });
	// 6: Chhoti Chaupar (West Pink City Hub)
	Nodes.Add(FRajasthanRoadNode{ 6, FVector(-120000.0f, 0.0f, 0.0f), { 3, 7 }, 35.0f, 2, false });
	// 7: Ajmeri Gate Junction
	Nodes.Add(FRajasthanRoadNode{ 7, FVector(-140000.0f, -150000.0f, 0.0f), { 5, 6, 8 }, 50.0f, 4, false });
	// 8: Panch Batti Roundabout (MI Road Hub)
	Nodes.Add(FRajasthanRoadNode{ 8, FVector(-280000.0f, -150000.0f, 0.0f), { 7, 9, 10 }, 50.0f, 4, false });
	// 9: Sindhi Camp Interstate Bus Terminal
	Nodes.Add(FRajasthanRoadNode{ 9, FVector(-280000.0f, -50000.0f, 0.0f), { 5, 8, 10 }, 45.0f, 4, false });
	// 10: Jaipur Junction Elevated Flyover
	Nodes.Add(FRajasthanRoadNode{ 10, FVector(-420000.0f, -80000.0f, 1500.0f), { 8, 9, 11 }, 60.0f, 4, true });
	// 11: NH48 Highway Western Interchange
	Nodes.Add(FRajasthanRoadNode{ 11, FVector(-650000.0f, -100000.0f, 0.0f), { 10, 12 }, 90.0f, 6, false });
	// 12: Thar Desert Outskirts & Highway Bypass
	Nodes.Add(FRajasthanRoadNode{ 12, FVector(-900000.0f, 150000.0f, -1000.0f), { 11 }, 80.0f, 4, false });

	// Segments Construction
	// 1. Amer Fortress Pass (2-lane winding scenic road)
	BuildRoadSegment(101, 0, 1, ERajasthanRoadType::Residential, 1, 1, 50.0f, false);
	// 2. Jal Mahal Causeway (4-lane lakefront avenue)
	BuildRoadSegment(102, 1, 2, ERajasthanRoadType::ArterialAvenue, 2, 2, 60.0f, false);
	// 3. Zorawar Singh Gate corridor to Badi Chaupar (One-way walled city gate flow)
	BuildRoadSegment(103, 2, 3, ERajasthanRoadType::MarketStreet, 2, 0, 40.0f, true);
	// 4. Johari Bazaar (Narrow traditional market, 1 lane forward, 1 lane backward)
	BuildRoadSegment(104, 3, 4, ERajasthanRoadType::MarketStreet, 1, 1, 30.0f, false);
	// 5. Johari Bazaar South to Sanganeri Gate
	BuildRoadSegment(105, 4, 5, ERajasthanRoadType::MarketStreet, 1, 1, 35.0f, false);
	// 6. Badi Chaupar to Chhoti Chaupar (East-West Pink City axis)
	BuildRoadSegment(106, 3, 6, ERajasthanRoadType::MarketStreet, 1, 1, 35.0f, false);
	// 7. Chhoti Chaupar to Ajmeri Gate
	BuildRoadSegment(107, 6, 7, ERajasthanRoadType::ArterialAvenue, 2, 2, 45.0f, false);
	// 8. Sanganeri Gate to Ajmeri Gate (Outer city wall boulevard)
	BuildRoadSegment(108, 5, 7, ERajasthanRoadType::ArterialAvenue, 2, 2, 50.0f, false);
	// 9. Ajmeri Gate to Panch Batti (MI Road commercial corridor)
	BuildRoadSegment(109, 7, 8, ERajasthanRoadType::ArterialAvenue, 2, 2, 55.0f, false);
	// 10. Panch Batti to Sindhi Camp (Bus transit corridor)
	BuildRoadSegment(110, 8, 9, ERajasthanRoadType::ArterialAvenue, 2, 2, 45.0f, false);
	// 11. Panch Batti to Jaipur Junction Flyover
	BuildRoadSegment(111, 8, 10, ERajasthanRoadType::FlyoverBridge, 2, 2, 60.0f, false);
	// 12. Jaipur Junction to NH48 Highway Western Interchange
	BuildRoadSegment(112, 10, 11, ERajasthanRoadType::Highway, 3, 3, 90.0f, false);
	// 13. NH48 Highway to Thar Desert Badlands
	BuildRoadSegment(113, 11, 12, ERajasthanRoadType::Highway, 2, 2, 80.0f, false);

	// Intersections Construction
	// 1. Badi Chaupar Junction (Hawa Mahal Center, 4-way traffic signals)
	BuildIntersection(201, TEXT("Badi Chaupar Traffic Signal"), Nodes[3].Location, 2200.0f, { 103, 106 }, { 104, 106 });
	// 2. Ajmeri Gate Junction (3-way arterial junction)
	BuildIntersection(202, TEXT("Ajmeri Gate Junction"), Nodes[7].Location, 2400.0f, { 107, 108 }, { 109 });
	// 3. Panch Batti Roundabout (MI Road central circle)
	BuildIntersection(203, TEXT("Panch Batti Roundabout"), Nodes[8].Location, 3200.0f, { 109, 110 }, { 111 });
	// 4. Sindhi Camp Transit Junction
	BuildIntersection(204, TEXT("Sindhi Camp Bus Hub"), Nodes[9].Location, 2500.0f, { 110 }, { 111 });
	// 5. Jaipur Junction Railway Flyover Ramp
	BuildIntersection(205, TEXT("Jaipur Junction Flyover Ramp"), Nodes[10].Location, 2800.0f, { 111 }, { 112 });
}

void URajasthanRoadNetworkManager::BuildRoadSegment(int32 SegmentID, int32 StartNodeID, int32 EndNodeID, ERajasthanRoadType RoadType, int32 ForwardLanes, int32 BackwardLanes, float SpeedLimit, bool bOneWay)
{
	const FRajasthanRoadNode* StartNode = Nodes.FindByPredicate([StartNodeID](const FRajasthanRoadNode& N) { return N.NodeID == StartNodeID; });
	const FRajasthanRoadNode* EndNode = Nodes.FindByPredicate([EndNodeID](const FRajasthanRoadNode& N) { return N.NodeID == EndNodeID; });

	if (!StartNode || !EndNode)
	{
		return;
	}

	FRajasthanRoadSegment Segment;
	Segment.SegmentID = SegmentID;
	Segment.StartNodeID = StartNodeID;
	Segment.EndNodeID = EndNodeID;
	Segment.RoadType = RoadType;
	Segment.ForwardLanesCount = ForwardLanes;
	Segment.BackwardLanesCount = bOneWay ? 0 : BackwardLanes;
	Segment.SpeedLimitKmph = SpeedLimit;
	Segment.bIsOneWay = bOneWay;
	Segment.SegmentLengthMeters = FVector::Dist(StartNode->Location, EndNode->Location) * 0.01f;

	const FVector Dir = (EndNode->Location - StartNode->Location).GetSafeNormal();
	const FVector RightVec = FVector::CrossProduct(Dir, FVector::UpVector).GetSafeNormal();
	const float StandardLaneWidth = 350.0f; // 3.5 meters

	// Generate Forward Lanes (driving on Left in India: offset to Left relative to Dir)
	int32 PrevForwardLaneID = INDEX_NONE;
	for (int32 i = 0; i < ForwardLanes; ++i)
	{
		const int32 LaneID = SegmentID * 10 + i;
		FRajasthanLaneData Lane;
		Lane.LaneID = LaneID;
		Lane.ParentSegmentID = SegmentID;
		Lane.LaneIndexFromLeft = i;
		Lane.LaneWidth = StandardLaneWidth;
		Lane.SpeedLimitKmph = SpeedLimit;
		Lane.bIsForwardDirection = true;

		// Indian Left Hand Drive: Driving lane is Left (-RightVec), Overtaking lane is Right (closer to center)
		const float LateralOffset = -(float(ForwardLanes - i - 0.5f) * StandardLaneWidth);

		// Interpolate 5 waypoints along segment length
		for (int32 w = 0; w <= 4; ++w)
		{
			const float Alpha = float(w) / 4.0f;
			const FVector Centerline = FMath::Lerp(StartNode->Location, EndNode->Location, Alpha);
			Lane.CenterlineWaypoints.Add(Centerline + (RightVec * LateralOffset));
		}

		if (PrevForwardLaneID != INDEX_NONE)
		{
			Lane.LeftNeighborLaneID = PrevForwardLaneID;
			if (FRajasthanLaneData* PrevLane = Lanes.Find(PrevForwardLaneID))
			{
				PrevLane->RightNeighborLaneID = LaneID;
			}
		}

		Lanes.Add(LaneID, Lane);
		Segment.LaneIDs.Add(LaneID);
		PrevForwardLaneID = LaneID;
	}

	// Generate Backward Lanes (if not one-way)
	if (!bOneWay && BackwardLanes > 0)
	{
		int32 PrevBackwardLaneID = INDEX_NONE;
		for (int32 i = 0; i < BackwardLanes; ++i)
		{
			const int32 LaneID = SegmentID * 10 + ForwardLanes + i;
			FRajasthanLaneData Lane;
			Lane.LaneID = LaneID;
			Lane.ParentSegmentID = SegmentID;
			Lane.LaneIndexFromLeft = i;
			Lane.LaneWidth = StandardLaneWidth;
			Lane.SpeedLimitKmph = SpeedLimit;
			Lane.bIsForwardDirection = false;

			// Opposite direction flows from EndNode to StartNode
			const float LateralOffset = float(i + 0.5f) * StandardLaneWidth;

			for (int32 w = 0; w <= 4; ++w)
			{
				const float Alpha = float(w) / 4.0f;
				// Backward: from EndNode to StartNode
				const FVector Centerline = FMath::Lerp(EndNode->Location, StartNode->Location, Alpha);
				Lane.CenterlineWaypoints.Add(Centerline + (RightVec * LateralOffset));
			}

			if (PrevBackwardLaneID != INDEX_NONE)
			{
				Lane.LeftNeighborLaneID = PrevBackwardLaneID;
				if (FRajasthanLaneData* PrevLane = Lanes.Find(PrevBackwardLaneID))
				{
					PrevLane->RightNeighborLaneID = LaneID;
				}
			}

			Lanes.Add(LaneID, Lane);
			Segment.LaneIDs.Add(LaneID);
			PrevBackwardLaneID = LaneID;
		}
	}

	Segments.Add(Segment);
}

void URajasthanRoadNetworkManager::BuildIntersection(int32 InterID, const FName& Name, const FVector& Center, float Radius, const TArray<int32>& InSegments, const TArray<int32>& OutSegments)
{
	FRajasthanIntersectionData Inter;
	Inter.IntersectionID = InterID;
	Inter.IntersectionName = Name;
	Inter.CenterLocation = Center;
	Inter.ClearanceRadius = Radius;
	Inter.bHasTrafficLight = true;
	Inter.IncomingSegmentIDs = InSegments;
	Inter.OutgoingSegmentIDs = OutSegments;
	Inter.ActiveGreenPhaseIndex = 0;
	Inter.CurrentPhaseElapsedSec = 0.0f;
	Inter.GreenPhaseDurationSec = 22.0f;
	Inter.YellowPhaseDurationSec = 3.5f;
	Inter.bEmergencyPreempted = false;
	Intersections.Add(Inter);
}

bool URajasthanRoadNetworkManager::FindNearestLane(const FVector& WorldPos, int32& OutLaneID, int32& OutNearestWaypointIndex, float& OutDistSq) const
{
	OutLaneID = INDEX_NONE;
	OutNearestWaypointIndex = INDEX_NONE;
	OutDistSq = TNumericLimits<float>::Max();

	for (const auto& Pair : Lanes)
	{
		const FRajasthanLaneData& Lane = Pair.Value;
		for (int32 w = 0; w < Lane.CenterlineWaypoints.Num(); ++w)
		{
			const float D2 = FVector::DistSquared(WorldPos, Lane.CenterlineWaypoints[w]);
			if (D2 < OutDistSq)
			{
				OutDistSq = D2;
				OutLaneID = Lane.LaneID;
				OutNearestWaypointIndex = w;
			}
		}
	}

	return OutLaneID != INDEX_NONE;
}

bool URajasthanRoadNetworkManager::GetLaneWaypoint(int32 LaneID, int32 WaypointIndex, FVector& OutLocation) const
{
	if (const FRajasthanLaneData* Lane = Lanes.Find(LaneID))
	{
		if (Lane->CenterlineWaypoints.IsValidIndex(WaypointIndex))
		{
			OutLocation = Lane->CenterlineWaypoints[WaypointIndex];
			return true;
		}
	}
	return false;
}

int32 URajasthanRoadNetworkManager::GetLaneWaypointCount(int32 LaneID) const
{
	if (const FRajasthanLaneData* Lane = Lanes.Find(LaneID))
	{
		return Lane->CenterlineWaypoints.Num();
	}
	return 0;
}

bool URajasthanRoadNetworkManager::GetLaneData(int32 LaneID, FRajasthanLaneData& OutLaneData) const
{
	if (const FRajasthanLaneData* Lane = Lanes.Find(LaneID))
	{
		OutLaneData = *Lane;
		return true;
	}
	return false;
}

bool URajasthanRoadNetworkManager::GetSegmentData(int32 SegmentID, FRajasthanRoadSegment& OutSegment) const
{
	const FRajasthanRoadSegment* Seg = Segments.FindByPredicate([SegmentID](const FRajasthanRoadSegment& S) { return S.SegmentID == SegmentID; });
	if (Seg)
	{
		OutSegment = *Seg;
		return true;
	}
	return false;
}

FRajasthanIntersectionData* URajasthanRoadNetworkManager::GetIntersectionMutable(int32 IntersectionID)
{
	return Intersections.FindByPredicate([IntersectionID](const FRajasthanIntersectionData& I) { return I.IntersectionID == IntersectionID; });
}

int32 URajasthanRoadNetworkManager::GetNextConnectingLane(int32 CurrentLaneID, bool bPreferLeftTurn, bool bPreferRightTurn) const
{
	const FRajasthanLaneData* CurrentLane = Lanes.Find(CurrentLaneID);
	if (!CurrentLane)
	{
		return INDEX_NONE;
	}

	const FRajasthanRoadSegment* CurrentSeg = Segments.FindByPredicate([CurrentLane](const FRajasthanRoadSegment& S) { return S.SegmentID == CurrentLane->ParentSegmentID; });
	if (!CurrentSeg)
	{
		return INDEX_NONE;
	}

	// Determine destination node ID
	const int32 TargetNodeID = CurrentLane->bIsForwardDirection ? CurrentSeg->EndNodeID : CurrentSeg->StartNodeID;

	// Find outgoing segments from TargetNodeID
	TArray<int32> NextCandidates;
	for (const FRajasthanRoadSegment& Seg : Segments)
	{
		if (Seg.SegmentID == CurrentSeg->SegmentID)
		{
			continue;
		}

		if (Seg.StartNodeID == TargetNodeID && Seg.ForwardLanesCount > 0)
		{
			NextCandidates.Add(Seg.SegmentID * 10); // First forward lane
		}
		else if (Seg.EndNodeID == TargetNodeID && !Seg.bIsOneWay && Seg.BackwardLanesCount > 0)
		{
			NextCandidates.Add(Seg.SegmentID * 10 + Seg.ForwardLanesCount); // First backward lane
		}
	}

	if (NextCandidates.Num() > 0)
	{
		// In India, left turns are near-side turns, right turns require crossing oncoming lane
		if (bPreferLeftTurn && NextCandidates.Num() > 1)
		{
			return NextCandidates[0];
		}
		if (bPreferRightTurn && NextCandidates.Num() > 1)
		{
			return NextCandidates.Last();
		}

		const int32 SelectedIndex = FMath::RandRange(0, NextCandidates.Num() - 1);
		return NextCandidates[SelectedIndex];
	}

	// Loopback / U-turn on opposite lane if dead end
	for (const auto& Pair : Lanes)
	{
		if (Pair.Value.ParentSegmentID == CurrentLane->ParentSegmentID && Pair.Value.bIsForwardDirection != CurrentLane->bIsForwardDirection)
		{
			return Pair.Key;
		}
	}

	return CurrentLaneID;
}

bool URajasthanRoadNetworkManager::GetRandomSpawnLocation(EJaipurDistrict District, FVector& OutLocation, FRotator& OutRotation, int32& OutLaneID) const
{
	if (Lanes.Num() == 0)
	{
		return false;
	}

	// Filter lanes according to district or pick random
	TArray<int32> AvailableLaneIDs;
	Lanes.GenerateKeyArray(AvailableLaneIDs);

	const int32 PickedKey = AvailableLaneIDs[FMath::RandRange(0, AvailableLaneIDs.Num() - 1)];
	const FRajasthanLaneData& Lane = Lanes[PickedKey];

	if (Lane.CenterlineWaypoints.Num() >= 2)
	{
		const int32 WaypointIdx = FMath::RandRange(0, Lane.CenterlineWaypoints.Num() - 2);
		OutLocation = Lane.CenterlineWaypoints[WaypointIdx];
		const FVector Dir = (Lane.CenterlineWaypoints[WaypointIdx + 1] - OutLocation).GetSafeNormal();
		OutRotation = Dir.Rotation();
		OutLaneID = Lane.LaneID;
		return true;
	}

	return false;
}

int32 URajasthanRoadNetworkManager::FindEnclosingIntersection(const FVector& WorldLocation) const
{
	for (const FRajasthanIntersectionData& Inter : Intersections)
	{
		const float DistSq = FVector::DistSquared(WorldLocation, Inter.CenterLocation);
		if (DistSq <= FMath::Square(Inter.ClearanceRadius))
		{
			return Inter.IntersectionID;
		}
	}
	return INDEX_NONE;
}
