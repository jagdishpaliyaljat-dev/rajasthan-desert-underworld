// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/PlayerCameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Pawn.h"

UPlayerCameraComponent::UPlayerCameraComponent()
	: OutdoorTargetArmLength(350.0f)
	, IndoorTargetArmLength(180.0f)
	, MinArmLength(120.0f)
	, MaxArmLength(450.0f)
	, TouchYawSensitivity(1.0f)
	, TouchPitchSensitivity(0.85f)
	, ProbeSize(14.0f)
	, DistanceInterpSpeed(6.0f)
	, SpringArm(nullptr)
	, Camera(nullptr)
	, bIsIndoors(false)
	, DesiredArmLength(350.0f)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.0f; // Camera updates every frame for smooth tracking
}

void UPlayerCameraComponent::BeginPlay()
{
	Super::BeginPlay();
	DesiredArmLength = OutdoorTargetArmLength;
}

void UPlayerCameraComponent::InitializeCameraHierarchy(USpringArmComponent* InSpringArm, UCameraComponent* InCamera)
{
	SpringArm = InSpringArm;
	Camera = InCamera;

	if (SpringArm)
	{
		SpringArm->TargetArmLength = DesiredArmLength;
		SpringArm->ProbeSize = ProbeSize;
		SpringArm->bDoCollisionTest = true;
		SpringArm->bUsePawnControlRotation = true;
		SpringArm->bInheritPitch = true;
		SpringArm->bInheritYaw = true;
		SpringArm->bInheritRoll = false;
		SpringArm->bEnableCameraLag = true;
		SpringArm->CameraLagSpeed = 12.0f;
		SpringArm->bEnableCameraRotationLag = true;
		SpringArm->CameraRotationLagSpeed = 16.0f;
	}

	if (Camera)
	{
		Camera->bUsePawnControlRotation = false;
	}
}

void UPlayerCameraComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (SpringArm && !FMath::IsNearlyEqual(SpringArm->TargetArmLength, DesiredArmLength, 1.0f))
	{
		SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, DesiredArmLength, DeltaTime, DistanceInterpSpeed);
	}
}

void UPlayerCameraComponent::AddCameraLookDelta(float YawDelta, float PitchDelta)
{
	if (APawn* OwnerPawn = Cast<APawn>(GetOwner()))
	{
		OwnerPawn->AddControllerYawInput(YawDelta * TouchYawSensitivity);
		OwnerPawn->AddControllerPitchInput(PitchDelta * TouchPitchSensitivity);
	}
}

void UPlayerCameraComponent::SetIndoorMode(bool bInIndoor)
{
	bIsIndoors = bInIndoor;
	DesiredArmLength = bIsIndoors ? IndoorTargetArmLength : OutdoorTargetArmLength;
}

void UPlayerCameraComponent::SetZoomLevel(float ZoomRatio)
{
	ZoomRatio = FMath::Clamp(ZoomRatio, 0.0f, 1.0f);
	DesiredArmLength = FMath::Lerp(MinArmLength, MaxArmLength, ZoomRatio);
}
