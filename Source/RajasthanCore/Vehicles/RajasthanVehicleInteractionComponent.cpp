// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleInteractionComponent.h"
#include "Vehicles/RajasthanBaseVehicle.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"
#include "UI/RajasthanUIManagerSubsystem.h"

URajasthanVehicleInteractionComponent::URajasthanVehicleInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool URajasthanVehicleInteractionComponent::CanPawnEnter(APawn* InPawn)
{
	return InPawn != nullptr && CurrentDriver == nullptr && !bIsLocked;
}

bool URajasthanVehicleInteractionComponent::EnterDriverSeat(APawn* InPawn)
{
	if (!CanPawnEnter(InPawn))
	{
		return false;
	}

	ARajasthanBaseVehicle* Vehicle = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (!Vehicle)
	{
		return false;
	}

	CurrentDriver = InPawn;
	CachedController = Cast<APlayerController>(InPawn->GetController());

	// Hide character mesh and disable collision while driving
	if (ACharacter* Char = Cast<ACharacter>(InPawn))
	{
		Char->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Char->SetActorHiddenInGame(true);
		Char->AttachToActor(Vehicle, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	}

	// Transfer possession to vehicle
	if (CachedController)
	{
		CachedController->Possess(Vehicle);
	}

	// Update UI Mode
	if (UGameInstance* GI = Vehicle->GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::InVehicleHUD);
			UIMgr->ShowNotification(FText::FromString(TEXT("DRIVING VEHICLE")), 
				FText::Format(FText::FromString(TEXT("Ignition on for {0}.")), Vehicle->VehicleDisplayName), 0, 3.0f);
		}
	}

	OnDriverChanged.Broadcast(CurrentDriver);
	return true;
}

bool URajasthanVehicleInteractionComponent::ExitDriverSeat()
{
	if (!CurrentDriver)
	{
		return false;
	}

	ARajasthanBaseVehicle* Vehicle = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (!Vehicle)
	{
		return false;
	}

	APawn* ExitingDriver = CurrentDriver;
	CurrentDriver = nullptr;

	// Calculate exit offset to the left of the driver door
	FVector ExitLocation = Vehicle->GetActorLocation() - (Vehicle->GetActorRightVector() * 180.0f) + FVector(0.0f, 0.0f, 40.0f);

	if (ACharacter* Char = Cast<ACharacter>(ExitingDriver))
	{
		Char->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		Char->SetActorLocation(ExitLocation);
		Char->SetActorHiddenInGame(false);
		Char->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}

	// Restore possession to player character
	if (CachedController)
	{
		CachedController->Possess(ExitingDriver);
	}

	// Restore UI Mode
	if (UGameInstance* GI = Vehicle->GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::GameplayHUD);
		}
	}

	OnDriverChanged.Broadcast(nullptr);
	return true;
}
