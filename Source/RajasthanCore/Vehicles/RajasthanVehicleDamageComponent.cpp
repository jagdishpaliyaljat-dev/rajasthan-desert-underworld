// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleDamageComponent.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "Vehicles/RajasthanVehicleEngineComponent.h"

URajasthanVehicleDamageComponent::URajasthanVehicleDamageComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	CurrentHealth = MaxHealth;
}

void URajasthanVehicleDamageComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void URajasthanVehicleDamageComponent::ApplyCollisionDamage(float ImpactForce)
{
	if (ImpactForce < 200.0f || CurrentHealth <= 0.0f)
	{
		return; // Ignore minor grazing
	}

	float DamageAmount = (ImpactForce - 200.0f) * 0.15f;
	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	if (IsEngineOnFire())
	{
		OnCriticalStateChanged.Broadcast(true);
	}

	if (CurrentHealth <= 0.0f)
	{
		ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
		if (Owner && Owner->EngineComponent)
		{
			Owner->EngineComponent->StopEngine();
		}
		UE_LOG(LogTemp, Warning, TEXT("Vehicle totaled in high-speed desert collision!"));
	}
}

void URajasthanVehicleDamageComponent::RepairVehicle()
{
	CurrentHealth = MaxHealth;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	OnCriticalStateChanged.Broadcast(false);

	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (Owner && Owner->EngineComponent)
	{
		Owner->EngineComponent->StartEngine();
	}
}
