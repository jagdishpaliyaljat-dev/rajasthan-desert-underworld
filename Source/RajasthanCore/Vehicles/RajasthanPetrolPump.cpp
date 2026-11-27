// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanPetrolPump.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "Vehicles/RajasthanVehicleFuelComponent.h"
#include "Economy/RajasthanEconomySubsystem.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"

ARajasthanPetrolPump::ARajasthanPetrolPump()
{
	PrimaryActorTick.bCanEverTick = false;

	PumpMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PumpMesh"));
	RootComponent = PumpMesh;

	RefuelProximitySphere = CreateDefaultSubobject<USphereComponent>(TEXT("RefuelProximitySphere"));
	RefuelProximitySphere->SetupAttachment(RootComponent);
	RefuelProximitySphere->SetSphereRadius(450.0f);
	RefuelProximitySphere->SetCollisionProfileName(TEXT("Trigger"));
}

FText ARajasthanPetrolPump::GetInteractionPrompt_Implementation(APawn* Interactor)
{
	return FText::Format(FText::FromString(TEXT("Refuel Vehicle (₹{0}/Liter)")), FText::AsNumber(PricePerLiterRupees));
}

bool ARajasthanPetrolPump::CanInteract_Implementation(APawn* Interactor)
{
	ARajasthanBaseVehicle* Vehicle = Cast<ARajasthanBaseVehicle>(Interactor);
	if (!Vehicle)
	{
		// Interactor might be driver pawn inside vehicle
		if (Interactor)
		{
			Vehicle = Cast<ARajasthanBaseVehicle>(Interactor->GetVehicleBase());
		}
	}
	return (Vehicle != nullptr && Vehicle->FuelComponent && Vehicle->FuelComponent->GetFuelPercent() < 0.98f);
}

bool ARajasthanPetrolPump::PerformInteraction_Implementation(APawn* Interactor)
{
	ARajasthanBaseVehicle* Vehicle = Cast<ARajasthanBaseVehicle>(Interactor);
	if (!Vehicle && Interactor)
	{
		Vehicle = Cast<ARajasthanBaseVehicle>(Interactor->GetVehicleBase());
	}
	if (!Vehicle || !Vehicle->FuelComponent)
	{
		return false;
	}

	float Needed = Vehicle->FuelComponent->FuelCapacityLiters - Vehicle->FuelComponent->CurrentFuelLiters;
	int64 TotalCost = FMath::RoundToInt64(Needed * PricePerLiterRupees);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanEconomySubsystem* Econ = GI->GetSubsystem<URajasthanEconomySubsystem>())
		{
			if (Econ->DeductCash(TotalCost))
			{
				Vehicle->FuelComponent->Refuel(Needed);
				if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
				{
					UIMgr->ShowNotification(FText::FromString(TEXT("VEHICLE REFUELED")),
						FText::Format(FText::FromString(TEXT("Added {0}L for ₹{1}. Tank Full.")), 
						FText::AsNumber(FMath::RoundToInt(Needed)), FText::AsNumber(TotalCost)), 1, 3.5f);
				}
				return true;
			}
			else
			{
				if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
				{
					UIMgr->ShowNotification(FText::FromString(TEXT("REFUEL FAILED")),
						FText::FromString(TEXT("Insufficient cash to pay for fuel at pump.")), 2, 3.0f);
				}
			}
		}
	}
	return false;
}
