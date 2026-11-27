// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/PlayerCharacter.h"
#include "Player/PlayerHealthComponent.h"
#include "Player/PlayerStaminaComponent.h"
#include "Player/PlayerMovementComponent.h"
#include "Player/PlayerCameraComponent.h"
#include "Player/PlayerInteractionComponent.h"
#include "Player/PlayerCustomizationComponent.h"
#include "Player/MobileInputComponent.h"
#include "Player/CharacterAnimationComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Vehicles/RajasthanVehicleComponent.h"
#include "Player/RajasthanPlayerController.h"

APlayerCharacter::APlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UPlayerMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	// Instantiate Modular Components
	HealthComp = CreateDefaultSubobject<UPlayerHealthComponent>(TEXT("PlayerHealthComponent"));
	StaminaComp = CreateDefaultSubobject<UPlayerStaminaComponent>(TEXT("PlayerStaminaComponent"));
	CameraComp = CreateDefaultSubobject<UPlayerCameraComponent>(TEXT("PlayerCameraComponent"));
	InteractionComp = CreateDefaultSubobject<UPlayerInteractionComponent>(TEXT("PlayerInteractionComponent"));
	CustomizationComp = CreateDefaultSubobject<UPlayerCustomizationComponent>(TEXT("PlayerCustomizationComponent"));
	MobileInputComp = CreateDefaultSubobject<UMobileInputComponent>(TEXT("MobileInputComponent"));
	CharacterAnimComp = CreateDefaultSubobject<UCharacterAnimationComponent>(TEXT("CharacterAnimationComponent"));

	// Modular Skeletal Meshes for Customization
	HairMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HairMesh"));
	HairMesh->SetupAttachment(GetMesh());

	TurbanMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("TurbanMesh"));
	TurbanMesh->SetupAttachment(GetMesh());

	TorsoMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("TorsoMesh"));
	TorsoMesh->SetupAttachment(GetMesh());

	LegsMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("LegsMesh"));
	LegsMesh->SetupAttachment(GetMesh());

	FeetMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FeetMesh"));
	FeetMesh->SetupAttachment(GetMesh());
}

void APlayerCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// Bind Camera Hierarchy
	if (CameraComp && CameraBoom && FollowCamera)
	{
		CameraComp->InitializeCameraHierarchy(CameraBoom, FollowCamera);
	}

	// Bind Modular Meshes for Leader Pose
	if (CustomizationComp && GetMesh())
	{
		CustomizationComp->InitializeModularMeshes(
			GetMesh(),
			HairMesh,
			TurbanMesh,
			TorsoMesh,
			LegsMesh,
			FeetMesh
		);
	}
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (HealthComp)
	{
		HealthComp->OnDied.AddDynamic(this, &APlayerCharacter::OnPlayerDied);
	}

	if (MobileInputComp)
	{
		MobileInputComp->OnJoystickMoved.AddDynamic(this, &APlayerCharacter::HandleMobileJoystickInput);
		MobileInputComp->OnCameraLookDelta.AddDynamic(this, &APlayerCharacter::HandleMobileCameraSwipe);
	}
}

void APlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Coordinate Stamina with sprinting state
	if (bIsSprinting && StaminaComp)
	{
		const bool bCanContinueSprint = StaminaComp->ConsumeSprintStamina(DeltaSeconds);
		if (!bCanContinueSprint)
		{
			StopSprinting();
		}
	}
	else if (StaminaComp)
	{
		StaminaComp->RecoverStamina(DeltaSeconds);
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

float APlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (HealthComp)
	{
		if (CharacterAnimComp)
		{
			CharacterAnimComp->PlayActionMontage(ERajasthanActionMontage::HitReaction);
		}
		return HealthComp->ApplyDamage(DamageAmount, DamageCauser);
	}
	return Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
}

void APlayerCharacter::HandleMobileJoystickInput(float MoveX, float MoveY)
{
	if (Controller != nullptr && !IsInVehicle())
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MoveY);
		AddMovementInput(RightDirection, MoveX);

		// Auto sprint when joystick pushed past 85%
		if (MobileInputComp && MobileInputComp->IsSprintThresholdReached() && StaminaComp && StaminaComp->CanSprint())
		{
			StartSprinting();
		}
		else if (bIsSprinting && (!MobileInputComp || !MobileInputComp->IsSprintThresholdReached()))
		{
			StopSprinting();
		}
	}
}

void APlayerCharacter::HandleMobileCameraSwipe(float LookYaw, float LookPitch)
{
	if (CameraComp)
	{
		CameraComp->AddCameraLookDelta(LookYaw, LookPitch);
	}
}

void APlayerCharacter::HandleMobileActionJump()
{
	if (!IsInVehicle() && StaminaComp && StaminaComp->CanSprint())
	{
		StaminaComp->ConsumeJumpStamina();
		Jump();
	}
}

void APlayerCharacter::HandleMobileActionCrouch()
{
	ToggleCrouch();
}

void APlayerCharacter::HandleMobileActionInteract()
{
	if (IsInVehicle())
	{
		InitiateExitVehicle();
		return;
	}

	if (InteractionComp && InteractionComp->HasFocusedInteractable())
	{
		InteractionComp->TriggerInteraction();
	}
	else
	{
		// Fallback interaction trace
		Interact();
	}
}

void APlayerCharacter::HandleMobileActionAttack()
{
	if (CharacterAnimComp)
	{
		CharacterAnimComp->PlayActionMontage(ERajasthanActionMontage::AttackMelee);
	}
}

bool APlayerCharacter::InitiateEnterVehicle(AActor* VehicleActor)
{
	if (!VehicleActor || IsInVehicle())
	{
		return false;
	}

	if (CharacterAnimComp)
	{
		CharacterAnimComp->PlayActionMontage(ERajasthanActionMontage::EnterVehicleDriver);
	}

	return EnterVehicle(VehicleActor);
}

void APlayerCharacter::InitiateExitVehicle()
{
	if (!IsInVehicle())
	{
		return;
	}

	if (CharacterAnimComp)
	{
		CharacterAnimComp->PlayActionMontage(ERajasthanActionMontage::ExitVehicleDriver);
	}

	ExitVehicle();
}

void APlayerCharacter::OnPlayerDied(AActor* Killer)
{
	UE_LOG(LogTemp, Warning, TEXT("Player Character has fallen in the desert underworld."));
	SetActorEnableCollision(false);
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->DisableMovement();
	}
}

FText APlayerCharacter::GetInteractionPrompt_Implementation(APawn* Interactor)
{
	return FText::FromString(TEXT("Player Protagonist"));
}

bool APlayerCharacter::CanInteract_Implementation(APawn* Interactor)
{
	return false;
}

bool APlayerCharacter::PerformInteraction_Implementation(APawn* Interactor)
{
	return false;
}
