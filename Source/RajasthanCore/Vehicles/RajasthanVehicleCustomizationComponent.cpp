// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleCustomizationComponent.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "Vehicles/RajasthanVehicleDamageComponent.h"

URajasthanVehicleCustomizationComponent::URajasthanVehicleCustomizationComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void URajasthanVehicleCustomizationComponent::ApplyCustomization(const FRajasthanVehicleCustomizationData& NewData)
{
	ActiveCustomization = NewData;
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (!Owner) return;

	// Apply torque multiplier
	float TorqueBonus = 1.0f + (ActiveCustomization.EngineTuneTier * 0.12f);
	Owner->PerformanceSpecs.PeakTorqueNm *= TorqueBonus;

	// Apply armor bonus
	if (Owner->DamageComponent)
	{
		float ArmorBonus = 1.0f + (ActiveCustomization.ArmorTier * 0.25f);
		Owner->DamageComponent->MaxHealth *= ArmorBonus;
		Owner->DamageComponent->CurrentHealth = Owner->DamageComponent->MaxHealth;
	}
}

void URajasthanVehicleCustomizationComponent::SetPrimaryColor(FLinearColor Color)
{
	ActiveCustomization.PrimaryColor = Color;
}

void URajasthanVehicleCustomizationComponent::UpgradeEngine()
{
	if (ActiveCustomization.EngineTuneTier < 3)
	{
		ActiveCustomization.EngineTuneTier++;
		ApplyCustomization(ActiveCustomization);
	}
}

void URajasthanVehicleCustomizationComponent::UpgradeArmor()
{
	if (ActiveCustomization.ArmorTier < 2)
	{
		ActiveCustomization.ArmorTier++;
		ApplyCustomization(ActiveCustomization);
	}
}
