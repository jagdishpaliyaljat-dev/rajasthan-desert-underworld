// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/RajasthanCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "Player/RajasthanPlayerController.h"
#include "Inventory/RajasthanInventoryComponent.h"
#include "Vehicles/RajasthanVehicleComponent.h"

ARajasthanCharacter::ARajasthanCharacter()
	: MaxHealth(100.0f)
	, CurrentHealth(100.0f)
	, MaxArmor(100.0f)
	, CurrentArmor(0.0f)
	, MaxStamina(100.0f)
	, CurrentStamina(100.0f)
	, StaminaDrainRate(15.0f)
	, StaminaRecoveryRate(10.0f)
	, WalkSpeed(250.0f)
	, RunSpeed(500.0f)
	, SprintSpeed(750.0f)
	, CrouchSpeed(200.0f)
	, CurrentVehicle(nullptr)
	, bIsSprinting(false)
{
	PrimaryActorTick.bCanEverTick = true;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate character when the camera rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// Create camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 10.0f;

	// Create follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Create Inventory Component
	InventoryComponent = CreateDefaultSubobject<URajasthanInventoryComponent>(TEXT("InventoryComponent"));
}

void ARajasthanCharacter::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	CurrentStamina = MaxStamina;
}

void ARajasthanCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Manage Stamina Regeneration / Depletion
	if (bIsSprinting && GetCharacterMovement()->Velocity.SizeSquared() > 100.0f)
	{
		CurrentStamina = FMath::Clamp(CurrentStamina - (StaminaDrainRate * DeltaSeconds), 0.0f, MaxStamina);
		OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);

		if (CurrentStamina <= 0.0f)
		{
			StopSprinting();
		}
	}
	else if (CurrentStamina < MaxStamina)
	{
		CurrentStamina = FMath::Clamp(CurrentStamina + (StaminaRecoveryRate * DeltaSeconds), 0.0f, MaxStamina);
		OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
	}
}

void ARajasthanCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARajasthanCharacter::Move);
		}

		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ARajasthanCharacter::Look);
		}

		if (JumpAction)
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}

		if (SprintAction)
		{
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ARajasthanCharacter::StartSprinting);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ARajasthanCharacter::StopSprinting);
		}

		if (CrouchAction)
		{
			EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &ARajasthanCharacter::ToggleCrouch);
		}

		if (InteractAction)
		{
			EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ARajasthanCharacter::Interact);
		}

		if (AttackAction)
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &ARajasthanCharacter::Attack);
		}
	}
}

void ARajasthanCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr && !IsInVehicle())
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ARajasthanCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ARajasthanCharacter::StartSprinting()
{
	if (CurrentStamina > 10.0f && !bIsCrouched && !IsInVehicle())
	{
		bIsSprinting = true;
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void ARajasthanCharacter::StopSprinting()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
}

void ARajasthanCharacter::ToggleCrouch()
{
	if (bIsCrouched)
	{
		UnCrouch();
		GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
	}
	else
	{
		Crouch();
		GetCharacterMovement()->MaxWalkSpeed = CrouchSpeed;
	}
}

void ARajasthanCharacter::Interact()
{
	if (IsInVehicle())
	{
		ExitVehicle();
		return;
	}

	// Trace forward for interactive objects, doors, or vehicles
	FVector Start = FollowCamera->GetComponentLocation();
	FVector End = Start + (FollowCamera->GetForwardVector() * 400.0f);

	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params))
	{
		if (AActor* HitActor = HitResult.GetActor())
		{
			if (HitActor->FindComponentByClass<URajasthanVehicleComponent>())
			{
				EnterVehicle(HitActor);
			}
		}
	}
}

void ARajasthanCharacter::Attack()
{
	// Trigger attack animation montage or weapon fire via inventory/equipment
	UE_LOG(LogTemp, Log, TEXT("Player performed Attack action."));
}

bool ARajasthanCharacter::EnterVehicle(AActor* TargetVehicle)
{
	if (!TargetVehicle || IsInVehicle())
	{
		return false;
	}

	URajasthanVehicleComponent* VehicleComp = TargetVehicle->FindComponentByClass<URajasthanVehicleComponent>();
	if (!VehicleComp || !VehicleComp->RequestEnter(this))
	{
		return false;
	}

	CurrentVehicle = TargetVehicle;
	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
	AttachToActor(TargetVehicle, FAttachmentTransformRules::SnapToTargetNotIncludingScale);

	if (ARajasthanPlayerController* PC = Cast<ARajasthanPlayerController>(GetController()))
	{
		PC->SwitchToVehicleInput();
	}

	return true;
}

void ARajasthanCharacter::ExitVehicle()
{
	if (!IsInVehicle())
	{
		return;
	}

	if (URajasthanVehicleComponent* VehicleComp = CurrentVehicle->FindComponentByClass<URajasthanVehicleComponent>())
	{
		VehicleComp->RequestExit(this);
	}

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);

	// Position character slightly to the left of the vehicle
	FVector ExitLocation = CurrentVehicle->GetActorLocation() + (CurrentVehicle->GetActorRightVector() * -200.0f) + FVector(0, 0, 50);
	SetActorLocation(ExitLocation);

	CurrentVehicle = nullptr;

	if (ARajasthanPlayerController* PC = Cast<ARajasthanPlayerController>(GetController()))
	{
		PC->SwitchToOnFootInput();
	}
}

float ARajasthanCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	// Armor absorbs 70% of damage until depleted
	if (CurrentArmor > 0.0f)
	{
		float ArmorDamage = ActualDamage * 0.7f;
		float HealthDamage = ActualDamage * 0.3f;

		if (CurrentArmor >= ArmorDamage)
		{
			CurrentArmor -= ArmorDamage;
			ActualDamage = HealthDamage;
		}
		else
		{
			ActualDamage = (ArmorDamage - CurrentArmor) + HealthDamage;
			CurrentArmor = 0.0f;
		}
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - ActualDamage, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	if (CurrentHealth <= 0.0f)
	{
		// Player Death Handling
		UE_LOG(LogTemp, Warning, TEXT("Player died. Initiating respawn sequence."));
	}

	return ActualDamage;
}
