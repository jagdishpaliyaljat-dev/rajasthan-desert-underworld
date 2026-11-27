// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficVehicle.h"
#include "Traffic/RajasthanTrafficRulesComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

ARajasthanTrafficVehicle::ARajasthanTrafficVehicle()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.0f; // Managed adaptively via LOD

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetCollisionProfileName(TEXT("Vehicle"));
	CollisionBox->SetBoxExtent(FVector(220.0f, 90.0f, 75.0f));

	VehicleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleMesh"));
	VehicleMesh->SetupAttachment(RootComponent);
	VehicleMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	EngineAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("EngineAudio"));
	EngineAudio->SetupAttachment(RootComponent);
	EngineAudio->bAutoActivate = false;

	HornAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("HornAudio"));
	HornAudio->SetupAttachment(RootComponent);
	HornAudio->bAutoActivate = false;

	SirenAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("SirenAudio"));
	SirenAudio->SetupAttachment(RootComponent);
	SirenAudio->bAutoActivate = false;

	RulesComponent = CreateDefaultSubobject<URajasthanTrafficRulesComponent>(TEXT("RulesComponent"));

	VehicleSpecs = FRajasthanTrafficVehicleConfig::GetDefaultConfigForType(ERajasthanTrafficVehicleType::Car);
}

void ARajasthanTrafficVehicle::BeginPlay()
{
	Super::BeginPlay();
	LastCheckedLocation = GetActorLocation();
}

void ARajasthanTrafficVehicle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentAIState == ERajasthanTrafficAIState::InactiveInPool)
	{
		return;
	}

	if (HornCooldownTimer > 0.0f)
	{
		HornCooldownTimer -= DeltaTime;
	}

	// Kinematic physics simulation tailored for mobile
	SimulateKinematicMovement(DeltaTime);

	// Modulate engine audio pitch
	if (EngineAudio && EngineAudio->IsPlaying())
	{
		const float PitchRatio = FMath::Clamp(CurrentSpeedKmph / FMath::Max(10.0f, VehicleSpecs.MaxSpeedKmph), 0.6f, 1.8f);
		EngineAudio->SetPitchMultiplier(VehicleSpecs.EngineAudioPitchBase * PitchRatio);
	}
}

void ARajasthanTrafficVehicle::SetDrivingInputs(float InThrottle, float InBrake, float InSteering)
{
	ThrottleInput = FMath::Clamp(InThrottle, 0.0f, 1.0f);
	BrakeInput = FMath::Clamp(InBrake, 0.0f, 1.0f);
	SteeringInput = FMath::Clamp(InSteering, -1.0f, 1.0f);
}

void ARajasthanTrafficVehicle::SimulateKinematicMovement(float DeltaTime)
{
	// Convert speed to m/s
	float SpeedMps = (CurrentSpeedKmph * 1000.0f) / 3600.0f;

	// Calculate longitudinal acceleration
	float TargetAccel = 0.0f;
	if (BrakeInput > 0.05f)
	{
		const float BrakeForce = (BrakeInput > 0.8f) ? VehicleSpecs.EmergencyBraking : VehicleSpecs.NormalBraking;
		TargetAccel = -BrakeInput * BrakeForce;
	}
	else if (ThrottleInput > 0.05f)
	{
		TargetAccel = ThrottleInput * VehicleSpecs.NormalAcceleration;
	}
	else
	{
		// Rolling resistance and drag deceleration
		TargetAccel = -0.8f;
	}

	SpeedMps += TargetAccel * DeltaTime;
	const float MaxSpeedMps = (VehicleSpecs.MaxSpeedKmph * 1000.0f) / 3600.0f;
	SpeedMps = FMath::Clamp(SpeedMps, 0.0f, MaxSpeedMps);
	CurrentSpeedKmph = (SpeedMps * 3600.0f) / 1000.0f;

	// Yaw angular rate from steering input
	if (FMath::Abs(SteeringInput) > 0.01f && SpeedMps > 0.1f)
	{
		const float TurnRateDegPerSec = SteeringInput * VehicleSpecs.MaxSteeringAngle * (SpeedMps / FMath::Max(2.0f, MaxSpeedMps * 0.5f));
		const FRotator YawDelta(0.0f, TurnRateDegPerSec * DeltaTime, 0.0f);
		AddActorLocalRotation(YawDelta);
	}

	// Move forward along facing direction (1 m = 100 cm)
	const FVector MoveDelta = GetActorForwardVector() * (SpeedMps * 100.0f * DeltaTime);
	FHitResult HitResult;
	AddActorWorldOffset(MoveDelta, true, &HitResult);

	if (HitResult.bBlockingHit)
	{
		CurrentSpeedKmph = 0.0f;
	}
}

bool ARajasthanTrafficVehicle::PerformForwardSensorTraces(float& OutHitDistanceMeters, AActor*& OutHitActor, bool& bHitLeftWhisker, bool& bHitRightWhisker)
{
	OutHitDistanceMeters = 100.0f;
	OutHitActor = nullptr;
	bHitLeftWhisker = false;
	bHitRightWhisker = false;

	if (CurrentLODTier == ERajasthanTrafficLODTier::FarTopological)
	{
		return false; // Skip raycasts for distant vehicles to preserve mobile CPU budget
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const FVector Origin = GetActorLocation() + FVector(0.0f, 0.0f, 40.0f);
	const FVector Forward = GetActorForwardVector();
	const FVector Right = GetActorRightVector();

	// Dynamic sensor range proportional to speed: Base 12m + (Speed in m/s * 1.5s)
	const float SpeedMps = (CurrentSpeedKmph * 1000.0f) / 3600.0f;
	const float SensorDistanceCm = (12.0f + SpeedMps * 1.5f) * 100.0f;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// 1. Center Raycast
	const FVector CenterEnd = Origin + (Forward * SensorDistanceCm);
	FHitResult CenterHit;
	bool bCenterHit = World->LineTraceSingleByChannel(CenterHit, Origin, CenterEnd, ECC_WorldDynamic, Params);

	if (bCenterHit)
	{
		OutHitDistanceMeters = CenterHit.Distance * 0.01f;
		OutHitActor = CenterHit.GetActor();
		return true;
	}

	// 2. Whisker Raycasts (only on LOD 0: Near full simulation)
	if (CurrentLODTier == ERajasthanTrafficLODTier::NearFullPhysics)
	{
		// Left whisker angled 25 degrees
		const FVector LeftDir = (Forward - Right * 0.42f).GetSafeNormal();
		const FVector LeftEnd = Origin + (LeftDir * (SensorDistanceCm * 0.65f));
		FHitResult LeftHit;
		if (World->LineTraceSingleByChannel(LeftHit, Origin, LeftEnd, ECC_WorldDynamic, Params))
		{
			bHitLeftWhisker = true;
			OutHitDistanceMeters = LeftHit.Distance * 0.01f;
			OutHitActor = LeftHit.GetActor();
		}

		// Right whisker angled 25 degrees
		const FVector RightDir = (Forward + Right * 0.42f).GetSafeNormal();
		const FVector RightEnd = Origin + (RightDir * (SensorDistanceCm * 0.65f));
		FHitResult RightHit;
		if (World->LineTraceSingleByChannel(RightHit, Origin, RightEnd, ECC_WorldDynamic, Params))
		{
			bHitRightWhisker = true;
			if (!bHitLeftWhisker)
			{
				OutHitDistanceMeters = RightHit.Distance * 0.01f;
				OutHitActor = RightHit.GetActor();
			}
		}
	}

	return bHitLeftWhisker || bHitRightWhisker;
}

void ARajasthanTrafficVehicle::ActivateFromPool(const FVector& SpawnLocation, const FRotator& SpawnRotation, int32 AssignedLaneID, ERajasthanTrafficVehicleType InType)
{
	VehicleSpecs = FRajasthanTrafficVehicleConfig::GetDefaultConfigForType(InType);
	CurrentLaneID = AssignedLaneID;
	CurrentWaypointIndex = 0;
	CurrentSpeedKmph = 0.0f;
	CurrentAIState = ERajasthanTrafficAIState::Cruising;
	ThrottleInput = 0.0f;
	BrakeInput = 0.0f;
	SteeringInput = 0.0f;

	SetActorLocationAndRotation(SpawnLocation, SpawnRotation, false, nullptr, ETeleportType::ResetPhysics);
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	SetActorTickEnabled(true);

	if (EngineAudio)
	{
		EngineAudio->Play();
	}

	if (VehicleSpecs.bIsEmergencyVehicle && SirenAudio)
	{
		bSirenActive = true;
		SirenAudio->Play();
	}
	else
	{
		bSirenActive = false;
		if (SirenAudio)
		{
			SirenAudio->Stop();
		}
	}

	if (RulesComponent)
	{
		RulesComponent->RandomizeDriverStyle();
	}
}

void ARajasthanTrafficVehicle::ReturnToPool()
{
	CurrentAIState = ERajasthanTrafficAIState::InactiveInPool;
	CurrentLaneID = INDEX_NONE;
	CurrentSpeedKmph = 0.0f;

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	SetActorTickEnabled(false);

	if (EngineAudio)
	{
		EngineAudio->Stop();
	}
	if (HornAudio)
	{
		HornAudio->Stop();
	}
	if (SirenAudio)
	{
		SirenAudio->Stop();
	}
}

void ARajasthanTrafficVehicle::UpdateDistanceLOD(float DistanceToPlayerMeters)
{
	if (DistanceToPlayerMeters < 40.0f)
	{
		CurrentLODTier = ERajasthanTrafficLODTier::NearFullPhysics;
		SetActorTickInterval(0.0f); // Every frame
	}
	else if (DistanceToPlayerMeters < 100.0f)
	{
		CurrentLODTier = ERajasthanTrafficLODTier::MidKinematic;
		SetActorTickInterval(0.066f); // ~15Hz
	}
	else if (DistanceToPlayerMeters < 200.0f)
	{
		CurrentLODTier = ERajasthanTrafficLODTier::FarTopological;
		SetActorTickInterval(0.200f); // ~5Hz
	}
	else
	{
		CurrentLODTier = ERajasthanTrafficLODTier::Culled;
	}
}

void ARajasthanTrafficVehicle::TriggerHorn(bool bEmergencyBlast)
{
	if (HornCooldownTimer > 0.0f || !HornAudio)
	{
		return;
	}

	HornCooldownTimer = bEmergencyBlast ? 1.5f : 4.0f;
	HornAudio->SetPitchMultiplier(VehicleSpecs.HornPitch);
	HornAudio->Play();
}
