// Copyright Epic Games, Inc. All Rights Reserved.

#include "World/RajasthanInteriorPortal.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "Player/PlayerCharacter.h"
#include "Player/PlayerCameraComponent.h"

ARajasthanInteriorPortal::ARajasthanInteriorPortal()
	: InteriorType(EJaipurInteriorType::SafehouseHaveli)
	, BuildingName(FText::FromString(TEXT("Pink City Haveli")))
	, bIsExitPortal(false)
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerZone = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerZone"));
	RootComponent = TriggerZone;
	TriggerZone->SetBoxExtent(FVector(80.0f, 80.0f, 120.0f));
	TriggerZone->SetCollisionProfileName(TEXT("Trigger"));

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(RootComponent);
}

void ARajasthanInteriorPortal::BeginPlay()
{
	Super::BeginPlay();
}

FText ARajasthanInteriorPortal::GetInteractionPrompt_Implementation(APawn* Interactor)
{
	if (bIsExitPortal)
	{
		return FText::FromString(TEXT("Exit to Street"));
	}
	return FText::Format(FText::FromString(TEXT("Enter {0}")), BuildingName);
}

bool ARajasthanInteriorPortal::CanInteract_Implementation(APawn* Interactor)
{
	return Interactor != nullptr;
}

bool ARajasthanInteriorPortal::PerformInteraction_Implementation(APawn* Interactor)
{
	if (!Interactor)
	{
		return false;
	}

	ExecuteTransition(Interactor);
	return true;
}

void ARajasthanInteriorPortal::ExecuteTransition(APawn* Interactor)
{
	APlayerCharacter* Player = Cast<APlayerCharacter>(Interactor);

	if (bIsExitPortal)
	{
		// Teleport back to street exterior
		Interactor->SetActorTransform(ExteriorExitTransform);
		if (Player && Player->CameraComp)
		{
			Player->CameraComp->SetIndoorMode(false);
		}
		OnPlayerTransition.Broadcast(InteriorType, false);
		UE_LOG(LogTemp, Log, TEXT("Player exited interior to street."));
	}
	else
	{
		// Teleport into enterable building interior
		Interactor->SetActorTransform(InteriorSpawnTransform);
		if (Player && Player->CameraComp)
		{
			Player->CameraComp->SetIndoorMode(true);
		}
		OnPlayerTransition.Broadcast(InteriorType, true);
		UE_LOG(LogTemp, Log, TEXT("Player entered interior: %s"), *BuildingName.ToString());
	}
}
