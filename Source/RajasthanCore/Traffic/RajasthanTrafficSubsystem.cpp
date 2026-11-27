// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficSubsystem.h"
#include "GameFramework/Actor.h"

void URajasthanTrafficSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTemp, Log, TEXT("RajasthanTrafficSubsystem initialized. Max vehicle pool: %d"), MaxAllowedVehicles);
}

void URajasthanTrafficSubsystem::Deinitialize()
{
	ActiveVehicles.Empty();
	Super::Deinitialize();
}

void URajasthanTrafficSubsystem::SetMaxActiveVehicles(int32 MaxVehicles)
{
	MaxAllowedVehicles = FMath::Clamp(MaxVehicles, 5, 120);
}

void URajasthanTrafficSubsystem::RegisterTrafficVehicle(AActor* VehicleActor)
{
	if (VehicleActor && !ActiveVehicles.Contains(VehicleActor))
	{
		ActiveVehicles.Add(VehicleActor);
	}
}

void URajasthanTrafficSubsystem::UnregisterTrafficVehicle(AActor* VehicleActor)
{
	if (VehicleActor)
	{
		ActiveVehicles.Remove(VehicleActor);
	}
}

void URajasthanTrafficSubsystem::CullDistantVehicles(const FVector& PlayerLocation, float DespawnRadius)
{
	const float DespawnRadiusSq = FMath::Square(DespawnRadius);

	for (int32 i = ActiveVehicles.Num() - 1; i >= 0; --i)
	{
		AActor* Vehicle = ActiveVehicles[i];
		if (IsValid(Vehicle))
		{
			const float DistSq = FVector::DistSquared(PlayerLocation, Vehicle->GetActorLocation());
			if (DistSq > DespawnRadiusSq)
			{
				Vehicle->Destroy();
				ActiveVehicles.RemoveAt(i);
			}
		}
		else
		{
			ActiveVehicles.RemoveAt(i);
		}
	}
}
