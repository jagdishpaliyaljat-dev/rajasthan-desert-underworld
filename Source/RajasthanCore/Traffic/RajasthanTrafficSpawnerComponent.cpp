// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficSpawnerComponent.h"
#include "Traffic/RajasthanRoadNetworkManager.h"
#include "Traffic/RajasthanVehiclePoolManager.h"
#include "Traffic/RajasthanTrafficDensityManager.h"
#include "Traffic/RajasthanTrafficVehicle.h"
#include "Traffic/RajasthanTrafficVehicleController.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

URajasthanTrafficSpawnerComponent::URajasthanTrafficSpawnerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.5f; // 2Hz tick for spawner checks
}

void URajasthanTrafficSpawnerComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URajasthanTrafficSpawnerComponent::Setup(URajasthanRoadNetworkManager* InRoadNetwork, URajasthanVehiclePoolManager* InPoolManager, URajasthanTrafficDensityManager* InDensityManager)
{
	RoadNetwork = InRoadNetwork;
	PoolManager = InPoolManager;
	DensityManager = InDensityManager;
}

void URajasthanTrafficSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	SpawnTimer += DeltaTime;
	if (SpawnTimer >= SpawnIntervalSec)
	{
		SpawnTimer = 0.0f;

		// Fetch player position
		UWorld* World = GetWorld();
		if (!World)
		{
			return;
		}

		APlayerController* PC = World->GetFirstPlayerController();
		if (PC && PC->GetPawn())
		{
			const FVector PlayerLoc = PC->GetPawn()->GetActorLocation();
			const FVector PlayerFwd = PC->GetPawn()->GetActorForwardVector();
			TrySpawnTrafficVehicle(PlayerLoc, PlayerFwd);
		}
	}
}

bool URajasthanTrafficSpawnerComponent::TrySpawnTrafficVehicle(const FVector& PlayerLocation, const FVector& PlayerForward)
{
	if (!RoadNetwork || !PoolManager)
	{
		return false;
	}

	// Check if active vehicle count is below allowed target
	const int32 CurrentActive = PoolManager->GetActiveCount();
	// Default limit: 30 if no density manager
	const int32 MaxActive = DensityManager ? 35 : 30;

	if (CurrentActive >= MaxActive)
	{
		return false;
	}

	// Search for valid candidate lane within the spawn annulus
	const float MinRadiusSq = FMath::Square(MinSpawnRadiusMeters * 100.0f);
	const float MaxRadiusSq = FMath::Square(MaxSpawnRadiusMeters * 100.0f);

	const TMap<int32, FRajasthanLaneData>& AllLanes = RoadNetwork->GetAllLanes();
	TArray<int32> LaneKeyList;
	AllLanes.GenerateKeyArray(LaneKeyList);

	if (LaneKeyList.Num() == 0)
	{
		return false;
	}

	// Shuffle check up to 8 candidate lanes
	for (int32 Attempt = 0; Attempt < 8; ++Attempt)
	{
		const int32 RandomLaneID = LaneKeyList[FMath::RandRange(0, LaneKeyList.Num() - 1)];
		const FRajasthanLaneData& Lane = AllLanes[RandomLaneID];

		if (Lane.CenterlineWaypoints.Num() < 2)
		{
			continue;
		}

		const int32 WpIdx = FMath::RandRange(0, Lane.CenterlineWaypoints.Num() - 2);
		const FVector CandidatePos = Lane.CenterlineWaypoints[WpIdx];

		const float DistSqToPlayer = FVector::DistSquared(CandidatePos, PlayerLocation);
		if (DistSqToPlayer < MinRadiusSq || DistSqToPlayer > MaxRadiusSq)
		{
			continue;
		}

		// Never spawn directly inside the player's forward view cone
		if (IsLocationInsidePlayerVisionCone(CandidatePos, PlayerLocation, PlayerForward))
		{
			continue;
		}

		// Ensure no collision with other vehicles at spawn point
		if (!IsSpawnLocationClear(CandidatePos, 450.0f))
		{
			continue;
		}

		// Determine vehicle category for this area
		const ERajasthanTrafficVehicleType ChosenType = PickCategoryForDistrict(EJaipurDistrict::PinkCityCore);

		// Acquire from object pool
		ARajasthanTrafficVehicle* Vehicle = PoolManager->AcquireVehicle(ChosenType);
		if (Vehicle)
		{
			const FVector ForwardDir = (Lane.CenterlineWaypoints[WpIdx + 1] - CandidatePos).GetSafeNormal();
			const FRotator SpawnRot = ForwardDir.Rotation();

			Vehicle->ActivateFromPool(CandidatePos, SpawnRot, Lane.LaneID, ChosenType);
			Vehicle->CurrentWaypointIndex = WpIdx;

			return true;
		}
	}

	return false;
}

bool URajasthanTrafficSpawnerComponent::IsLocationInsidePlayerVisionCone(const FVector& CandidatePos, const FVector& PlayerPos, const FVector& PlayerForward) const
{
	const FVector ToCandidate = (CandidatePos - PlayerPos).GetSafeNormal2D();
	const FVector Forward2D = PlayerForward.GetSafeNormal2D();

	const float DotProduct = FVector::DotProduct(Forward2D, ToCandidate);
	const float DistMeters = FVector::Dist(CandidatePos, PlayerPos) * 0.01f;

	// Cos(35 degrees) ~= 0.819; if within 60 meters and inside forward 35 deg cone, reject
	if (DotProduct > 0.819f && DistMeters < 65.0f)
	{
		return true;
	}

	return false;
}

bool URajasthanTrafficSpawnerComponent::IsSpawnLocationClear(const FVector& TestLocation, float ClearanceRadiusCm) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	FCollisionShape SphereShape = FCollisionShape::MakeSphere(ClearanceRadiusCm);
	FCollisionQueryParams QueryParams;

	return !World->OverlapAnyTestByChannel(TestLocation + FVector(0.0f, 0.0f, 50.0f), FQuat::Identity, ECC_WorldDynamic, SphereShape, QueryParams);
}

ERajasthanTrafficVehicleType URajasthanTrafficSpawnerComponent::PickCategoryForDistrict(EJaipurDistrict District) const
{
	const float Roll = FMath::FRandRange(0.0f, 100.0f);

	switch (District)
	{
	case EJaipurDistrict::JohariBazaar:
	case EJaipurDistrict::BapuBazaar:
	case EJaipurDistrict::PinkCityCore:
		// Walled city market: heavy 2-wheelers & auto-rickshaws
		if (Roll < 35.0f) return ERajasthanTrafficVehicleType::AutoRickshaw;
		if (Roll < 60.0f) return ERajasthanTrafficVehicleType::Scooter;
		if (Roll < 85.0f) return ERajasthanTrafficVehicleType::Motorcycle;
		return ERajasthanTrafficVehicleType::Car;

	case EJaipurDistrict::BypassHighway:
		// Expressway: commercial trucks, buses, SUVs
		if (Roll < 35.0f) return ERajasthanTrafficVehicleType::Truck;
		if (Roll < 60.0f) return ERajasthanTrafficVehicleType::SUV;
		if (Roll < 80.0f) return ERajasthanTrafficVehicleType::Bus;
		return ERajasthanTrafficVehicleType::Car;

	case EJaipurDistrict::SindhiCamp:
		// Bus Terminal: City and roadways buses
		if (Roll < 40.0f) return ERajasthanTrafficVehicleType::Bus;
		if (Roll < 65.0f) return ERajasthanTrafficVehicleType::AutoRickshaw;
		if (Roll < 85.0f) return ERajasthanTrafficVehicleType::Car;
		return ERajasthanTrafficVehicleType::Motorcycle;

	case EJaipurDistrict::TharOutskirts:
		// Badlands / Rural: Tractors, SUVs, trucks
		if (Roll < 35.0f) return ERajasthanTrafficVehicleType::Tractor;
		if (Roll < 65.0f) return ERajasthanTrafficVehicleType::SUV;
		if (Roll < 85.0f) return ERajasthanTrafficVehicleType::Truck;
		return ERajasthanTrafficVehicleType::Motorcycle;

	default:
		// Standard MI Road Commercial corridor
		if (Roll < 35.0f) return ERajasthanTrafficVehicleType::Car;
		if (Roll < 60.0f) return ERajasthanTrafficVehicleType::SUV;
		if (Roll < 80.0f) return ERajasthanTrafficVehicleType::AutoRickshaw;
		if (Roll < 95.0f) return ERajasthanTrafficVehicleType::Motorcycle;
		return ERajasthanTrafficVehicleType::PoliceVehicle;
	}
}
