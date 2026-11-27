// Copyright Epic Games, Inc. All Rights Reserved.

#include "World/RajasthanRoadNetwork.h"

URajasthanRoadNetwork::URajasthanRoadNetwork()
{
	InitializeJaipurRoadGraph();
}

void URajasthanRoadNetwork::AddRoadNode(int32 ID, const FVector& Pos, const TArray<int32>& Connections, float SpeedLimit, bool bFlyover)
{
	FRajasthanRoadNode Node;
	Node.NodeID = ID;
	Node.Location = Pos;
	Node.ConnectedNodeIDs = Connections;
	Node.SpeedLimitKmph = SpeedLimit;
	Node.bIsFlyover = bFlyover;
	Nodes.Add(Node);
}

void URajasthanRoadNetwork::InitializeJaipurRoadGraph()
{
	Nodes.Empty();

	// Coordinate Frame: Center (0,0) is Badi Chaupar (Hawa Mahal). Scale: 1 unit = 1 cm.
	// 1. Amer Fortress (North Hillside)
	AddRoadNode(0, FVector(0.0f, 650000.0f, 15000.0f), { 1 }, 50.0f);

	// 2. Jal Mahal Lakefront Causeway
	AddRoadNode(1, FVector(0.0f, 380000.0f, 2000.0f), { 0, 2 }, 60.0f);

	// 3. Zorawar Singh Gate (Pink City Northern Entrance)
	AddRoadNode(2, FVector(0.0f, 180000.0f, 500.0f), { 1, 3 }, 40.0f);

	// 4. Badi Chaupar (Hawa Mahal Center)
	AddRoadNode(3, FVector(0.0f, 0.0f, 0.0f), { 2, 4, 6 }, 30.0f);

	// 5. Johari Bazaar (South corridor to Sanganeri Gate)
	AddRoadNode(4, FVector(0.0f, -120000.0f, 0.0f), { 3, 5 }, 30.0f);

	// 6. Sanganeri Gate (Pink City Southern Portal)
	AddRoadNode(5, FVector(0.0f, -220000.0f, 0.0f), { 4, 7, 9 }, 50.0f);

	// 7. Chhoti Chaupar (West Pink City Portal towards Ajmeri Gate)
	AddRoadNode(6, FVector(-120000.0f, 0.0f, 0.0f), { 3, 7 }, 35.0f);

	// 8. Ajmeri Gate / MI Road Junction
	AddRoadNode(7, FVector(-140000.0f, -150000.0f, 0.0f), { 5, 6, 8 }, 50.0f);

	// 9. MI Road Commercial Avenue (Panch Batti)
	AddRoadNode(8, FVector(-280000.0f, -150000.0f, 0.0f), { 7, 9, 10 }, 55.0f);

	// 10. Sindhi Camp Bus Terminal Hub
	AddRoadNode(9, FVector(-280000.0f, -50000.0f, 0.0f), { 5, 8, 10 }, 45.0f);

	// 11. Jaipur Junction Railway Flyover
	AddRoadNode(10, FVector(-420000.0f, -80000.0f, 1200.0f), { 8, 9, 11 }, 60.0f, true);

	// 12. NH48 Highway Western Interchange
	AddRoadNode(11, FVector(-650000.0f, -100000.0f, 0.0f), { 10, 12 }, 90.0f);

	// 13. Thar Desert Outskirts & Badlands Outpost
	AddRoadNode(12, FVector(-900000.0f, 150000.0f, -1000.0f), { 11 }, 70.0f);
}

int32 URajasthanRoadNetwork::FindNearestNode(const FVector& Location) const
{
	int32 NearestID = INDEX_NONE;
	float MinDistSq = TNumericLimits<float>::Max();

	for (const FRajasthanRoadNode& Node : Nodes)
	{
		const float DistSq = FVector::DistSquared(Location, Node.Location);
		if (DistSq < MinDistSq)
		{
			MinDistSq = DistSq;
			NearestID = Node.NodeID;
		}
	}

	return NearestID;
}

FRajasthanGPSRoute URajasthanRoadNetwork::CalculateGPSRoute(const FVector& StartLocation, const FVector& EndLocation)
{
	FRajasthanGPSRoute Route;
	Route.bHasValidRoute = false;

	if (Nodes.Num() < 2)
	{
		return Route;
	}

	const int32 StartNodeID = FindNearestNode(StartLocation);
	const int32 EndNodeID = FindNearestNode(EndLocation);

	if (StartNodeID == INDEX_NONE || EndNodeID == INDEX_NONE)
	{
		return Route;
	}

	if (StartNodeID == EndNodeID)
	{
		Route.bHasValidRoute = true;
		Route.Waypoints = { StartLocation, Nodes[StartNodeID].Location, EndLocation };
		Route.TotalDistanceMeters = (FVector::Dist(StartLocation, Nodes[StartNodeID].Location) + FVector::Dist(Nodes[StartNodeID].Location, EndLocation)) / 100.0f;
		Route.EstimatedDriveTimeSec = Route.TotalDistanceMeters / 12.0f;
		return Route;
	}

	// Dijkstra shortest path algorithm
	const int32 NumNodes = Nodes.Num();
	TArray<float> Distances;
	TArray<int32> PreviousNodes;
	TArray<bool> Visited;

	Distances.Init(TNumericLimits<float>::Max(), NumNodes);
	PreviousNodes.Init(INDEX_NONE, NumNodes);
	Visited.Init(false, NumNodes);

	Distances[StartNodeID] = 0.0f;

	for (int32 Step = 0; Step < NumNodes; ++Step)
	{
		int32 Current = INDEX_NONE;
		float BestDist = TNumericLimits<float>::Max();

		for (int32 i = 0; i < NumNodes; ++i)
		{
			if (!Visited[i] && Distances[i] < BestDist)
			{
				BestDist = Distances[i];
				Current = i;
			}
		}

		if (Current == INDEX_NONE || Current == EndNodeID)
		{
			break;
		}

		Visited[Current] = true;

		for (int32 NeighborID : Nodes[Current].ConnectedNodeIDs)
		{
			if (NeighborID >= 0 && NeighborID < NumNodes && !Visited[NeighborID])
			{
				const float EdgeDist = FVector::Dist(Nodes[Current].Location, Nodes[NeighborID].Location);
				const float NewDist = Distances[Current] + EdgeDist;

				if (NewDist < Distances[NeighborID])
				{
					Distances[NeighborID] = NewDist;
					PreviousNodes[NeighborID] = Current;
				}
			}
		}
	}

	// Reconstruct path
	if (Distances[EndNodeID] < TNumericLimits<float>::Max())
	{
		TArray<int32> PathNodeIDs;
		int32 Trace = EndNodeID;
		while (Trace != INDEX_NONE)
		{
			PathNodeIDs.Insert(Trace, 0);
			Trace = PreviousNodes[Trace];
		}

		Route.bHasValidRoute = true;
		Route.Waypoints.Add(StartLocation);
		for (int32 NodeIndex : PathNodeIDs)
		{
			Route.Waypoints.Add(Nodes[NodeIndex].Location);
		}
		Route.Waypoints.Add(EndLocation);

		Route.TotalDistanceMeters = Distances[EndNodeID] / 100.0f;
		// Average urban city drive speed: ~45 km/h (12.5 m/s)
		Route.EstimatedDriveTimeSec = Route.TotalDistanceMeters / 12.5f;
	}

	return Route;
}
