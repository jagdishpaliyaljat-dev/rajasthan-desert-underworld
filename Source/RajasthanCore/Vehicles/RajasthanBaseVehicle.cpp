// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanBaseVehicle.h"
#include "Vehicles/RajasthanVehiclePhysicsComponent.h"
#include "Vehicles/RajasthanVehicleEngineComponent.h"
#include "Vehicles/RajasthanVehicleDamageComponent.h"
#include "Vehicles/RajasthanVehicleFuelComponent.h"
#include "Vehicles/RajasthanVehicleCustomizationComponent.h"
#include "Vehicles/RajasthanVehicleCameraComponent.h"
#include "Vehicles/RajasthanVehicleInteractionComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/BoxComponent.h"

ARajasthanBaseVehicle::ARajasthanBaseVehicle()
	: VehicleID(FName("Thar4x4"))
	, VehicleDisplayName(FText::FromString(TEXT("Mahindra Thar 4x4 Desert Edition")))
	, VehicleCategory(ERajasthanVehicleCategory::SUV)
{
	PrimaryActorTick.bCanEverTick = true;

	VehicleMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("VehicleMesh"));
	RootComponent = VehicleMesh;
	VehicleMesh->SetSimulatePhysics(true);
	VehicleMesh->SetCollisionProfileName(TEXT("Vehicle"));

	InteractionTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionTrigger"));
	InteractionTrigger->SetupAttachment(RootComponent);
	InteractionTrigger->SetBoxExtent(FVector(250.0f, 150.0f, 120.0f));
	InteractionTrigger->SetCollisionProfileName(TEXT("Trigger"));

	// Modular components
	PhysicsComponent = CreateDefaultSubobject<URajasthanVehiclePhysicsComponent>(TEXT("PhysicsComponent"));
	EngineComponent = CreateDefaultSubobject<URajasthanVehicleEngineComponent>(TEXT("EngineComponent"));
	DamageComponent = CreateDefaultSubobject<URajasthanVehicleDamageComponent>(TEXT("DamageComponent"));
	FuelComponent = CreateDefaultSubobject<URajasthanVehicleFuelComponent>(TEXT("FuelComponent"));
	CustomizationComponent = CreateDefaultSubobject<URajasthanVehicleCustomizationComponent>(TEXT("CustomizationComponent"));
	CameraComponent = CreateDefaultSubobject<URajasthanVehicleCameraComponent>(TEXT("CameraComponent"));
	InteractionComponent = CreateDefaultSubobject<URajasthanVehicleInteractionComponent>(TEXT("InteractionComponent"));
}

void ARajasthanBaseVehicle::BeginPlay()
{
	Super::BeginPlay();
}

void ARajasthanBaseVehicle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	float Speed = GetCurrentSpeedKmph();
	OnSpeedChanged.Broadcast(Speed);
}

void ARajasthanBaseVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ARajasthanBaseVehicle::ApplyThrottle(float ThrottleValue)
{
	CurrentThrottle = FMath::Clamp(ThrottleValue, -1.0f, 1.0f);
	if (EngineComponent)
	{
		EngineComponent->SetThrottleInput(CurrentThrottle);
	}
}

void ARajasthanBaseVehicle::ApplySteering(float SteeringValue)
{
	CurrentSteering = FMath::Clamp(SteeringValue, -1.0f, 1.0f);
	if (PhysicsComponent)
	{
		PhysicsComponent->SetSteeringInput(CurrentSteering);
	}
}

void ARajasthanBaseVehicle::ApplyBraking(float BrakeValue)
{
	CurrentBrake = FMath::Clamp(BrakeValue, 0.0f, 1.0f);
	if (PhysicsComponent)
	{
		PhysicsComponent->SetBrakeInput(CurrentBrake);
	}
}

void ARajasthanBaseVehicle::ApplyHandbrake(bool bEngaged)
{
	bHandbrakeEngaged = bEngaged;
	if (PhysicsComponent)
	{
		PhysicsComponent->SetHandbrakeInput(bHandbrakeEngaged);
	}
}

void ARajasthanBaseVehicle::TriggerHorn()
{
	UE_LOG(LogTemp, Log, TEXT("Vehicle horn sound triggered"));
}

float ARajasthanBaseVehicle::GetCurrentSpeedKmph() const
{
	if (VehicleMesh)
	{
		return (VehicleMesh->GetPhysicsLinearVelocity().Size() * 0.036f); // cm/s to km/h
	}
	return 0.0f;
}

ERajasthanGear ARajasthanBaseVehicle::GetCurrentGear() const
{
	if (EngineComponent)
	{
		return EngineComponent->GetCurrentGear();
	}
	return ERajasthanGear::Neutral;
}

FText ARajasthanBaseVehicle::GetInteractionPrompt_Implementation(APawn* Interactor)
{
	return FText::Format(FText::FromString(TEXT("Drive {0}")), VehicleDisplayName);
}

bool ARajasthanBaseVehicle::CanInteract_Implementation(APawn* Interactor)
{
	if (InteractionComponent)
	{
		return InteractionComponent->CanPawnEnter(Interactor);
	}
	return true;
}

bool ARajasthanBaseVehicle::PerformInteraction_Implementation(APawn* Interactor)
{
	if (InteractionComponent)
	{
		return InteractionComponent->EnterDriverSeat(Interactor);
	}
	return false;
}
