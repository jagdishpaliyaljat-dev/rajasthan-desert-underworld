// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficDespawnerComponent.h"
#include "Traffic/RajasthanVehiclePoolManager.h"
#include "Traffic/RajasthanTrafficVehicle.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

URajasthanTrafficDespawnerComponent::URajasthanTrafficDespawnerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.5f;
}

void URajasthanTrafficDespawnerComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URajasthanTrafficDespawnerComponent::Setup(URajasthanVehiclePoolManager* InPoolManager)
{
	PoolManager = InPoolManager;
}

void URajasthanTrafficDespawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	EvaluationTimer += DeltaTime;
	if (EvaluationTimer >= EvaluationIntervalSec)
	{
		EvaluationTimer = 0.0f;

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
			ProcessDespawningAndLODs(PlayerLoc, PlayerFwd);
		}
	}
}

void URajasthanTrafficDespawnerComponent::ProcessDespawningAndLODs(const FVector& PlayerLocation, const FVector& PlayerForward)
{
	if (!PoolManager)
	{
		return;
	}

	const float MaxDespawnRadiusSq = FMath::Square(MaxDespawnRadiusMeters * 100.0f);
	const float BehindDespawnDistSq = FMath::Square(BehindPlayerDespawnDistanceMeters * 100.0f);

	// Copy array to allow safe removal
	TArray<ARajasthanTrafficVehicle*> ActiveList = PoolManager->GetActiveVehicles();

	for (ARajasthanTrafficVehicle* Vehicle : ActiveList)
	{
		if (!IsValid(Vehicle))
		{
			continue;
		}

		const FVector VehicleLoc = Vehicle->GetActorLocation();
		const float DistSq = FVector::DistSquared(VehicleLoc, PlayerLocation);
		const float DistMeters = FMath::Sqrt(DistSq) * 0.01f;

		// 1. Beyond max radius check
		if (DistSq > MaxDespawnRadiusSq)
		{
			PoolManager->ReleaseVehicle(Vehicle);
			continue;
		}

		// 2. Behind player and out of view check
		if (DistSq > BehindDespawnDistSq)
		{
			const FVector ToVehicle = (VehicleLoc - PlayerLocation).GetSafeNormal2D();
			const float Dot = FVector::DotProduct(PlayerForward.GetSafeNormal2D(), ToVehicle);

			// Behind player (Dot < -0.3 means angle > 107 degrees)
			if (Dot < -0.3f)
			{
				PoolManager->ReleaseVehicle(Vehicle);
				continue;
			}
		}

		// 3. Update LOD Tier for remaining active vehicle
		Vehicle->UpdateDistanceLOD(DistMeters);
	}
}
