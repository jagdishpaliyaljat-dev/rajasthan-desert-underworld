// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleCameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Vehicles/RajasthanBaseVehicle.h"

URajasthanVehicleCameraComponent::URajasthanVehicleCameraComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("VehicleSpringArm"));
	SpringArm->TargetArmLength = 550.0f;
	SpringArm->SocketOffset = FVector(0.0f, 0.0f, 150.0f);
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 12.0f;
	SpringArm->bEnableCameraRotationLag = true;
	SpringArm->CameraRotationLagSpeed = 15.0f;
	SpringArm->bInheritPitch = true;
	SpringArm->bInheritYaw = true;
	SpringArm->bInheritRoll = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleCamera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
}

void URajasthanVehicleCameraComponent::BeginPlay()
{
	Super::BeginPlay();
	if (AActor* Owner = GetOwner())
	{
		SpringArm->AttachToComponent(Owner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	}
	ApplyCameraPreset(ActiveCameraMode);
}

void URajasthanVehicleCameraComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Dynamic FOV scaling based on speed
	ARajasthanBaseVehicle* Owner = Cast<ARajasthanBaseVehicle>(GetOwner());
	if (Owner && Camera)
	{
		float Speed = Owner->GetCurrentSpeedKmph();
		float TargetFOV = 90.0f + FMath::Clamp(Speed * 0.15f, 0.0f, 25.0f);
		Camera->FieldOfView = FMath::FInterpTo(Camera->FieldOfView, TargetFOV, DeltaTime, 4.0f);
	}
}

void URajasthanVehicleCameraComponent::CycleCameraMode()
{
	uint8 Next = (static_cast<uint8>(ActiveCameraMode) + 1) % 4;
	SetCameraMode(static_cast<ERajasthanVehicleCameraMode>(Next));
}

void URajasthanVehicleCameraComponent::SetCameraMode(ERajasthanVehicleCameraMode NewMode)
{
	ActiveCameraMode = NewMode;
	ApplyCameraPreset(ActiveCameraMode);
}

void URajasthanVehicleCameraComponent::ApplyCameraPreset(ERajasthanVehicleCameraMode Mode)
{
	if (!SpringArm) return;

	switch (Mode)
	{
	case ERajasthanVehicleCameraMode::ChaseClose:
		SpringArm->TargetArmLength = 550.0f;
		SpringArm->SocketOffset = FVector(0.0f, 0.0f, 140.0f);
		SpringArm->bUsePawnControlRotation = true;
		break;
	case ERajasthanVehicleCameraMode::ChaseFar:
		SpringArm->TargetArmLength = 850.0f;
		SpringArm->SocketOffset = FVector(0.0f, 0.0f, 220.0f);
		SpringArm->bUsePawnControlRotation = true;
		break;
	case ERajasthanVehicleCameraMode::HoodBumper:
		SpringArm->TargetArmLength = 0.0f;
		SpringArm->SocketOffset = FVector(180.0f, 0.0f, 85.0f);
		SpringArm->bUsePawnControlRotation = false;
		break;
	case ERajasthanVehicleCameraMode::CockpitInterior:
		SpringArm->TargetArmLength = 0.0f;
		SpringArm->SocketOffset = FVector(20.0f, -35.0f, 115.0f); // Driver seat offset
		SpringArm->bUsePawnControlRotation = false;
		break;
	}
}
