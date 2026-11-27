// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Player/RajasthanCharacter.h"
#include "Player/RajasthanInteractableInterface.h"
#include "PlayerCharacter.generated.h"

class UPlayerMovementComponent;
class UPlayerInteractionComponent;
class UPlayerHealthComponent;
class UPlayerStaminaComponent;
class UPlayerCustomizationComponent;
class UPlayerCameraComponent;
class UMobileInputComponent;
class UCharacterAnimationComponent;
class USkeletalMeshComponent;

/**
 * AAA Playable Protagonist for Rajasthan: The Desert Underworld
 * Fully modular architecture separating Health, Stamina, Customization, Input, Movement, and Camera.
 */
UCLASS()
class RAJASTHANCORE_API APlayerCharacter : public ARajasthanCharacter, public IRajasthanInteractableInterface
{
	GENERATED_BODY()

public:
	APlayerCharacter(const FObjectInitializer& ObjectInitializer);

	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	/** Modular Player Subsystems */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Health")
	TObjectPtr<UPlayerHealthComponent> HealthComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Stamina")
	TObjectPtr<UPlayerStaminaComponent> StaminaComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Camera")
	TObjectPtr<UPlayerCameraComponent> CameraComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Interaction")
	TObjectPtr<UPlayerInteractionComponent> InteractionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Customization")
	TObjectPtr<UPlayerCustomizationComponent> CustomizationComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Mobile")
	TObjectPtr<UMobileInputComponent> MobileInputComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Animation")
	TObjectPtr<UCharacterAnimationComponent> CharacterAnimComp;

	/** Modular Skeletal Meshes for Indian Protagonist Customization */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh|Modular")
	TObjectPtr<USkeletalMeshComponent> HairMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh|Modular")
	TObjectPtr<USkeletalMeshComponent> TurbanMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh|Modular")
	TObjectPtr<USkeletalMeshComponent> TorsoMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh|Modular")
	TObjectPtr<USkeletalMeshComponent> LegsMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh|Modular")
	TObjectPtr<USkeletalMeshComponent> FeetMesh;

	/** Mobile Touch Control Handlers */
	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void HandleMobileJoystickInput(float MoveX, float MoveY);

	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void HandleMobileCameraSwipe(float LookYaw, float LookPitch);

	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void HandleMobileActionJump();

	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void HandleMobileActionCrouch();

	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void HandleMobileActionInteract();

	UFUNCTION(BlueprintCallable, Category = "MobileInput")
	void HandleMobileActionAttack();

	/** Vehicle Entry / Exit with Animation Montages */
	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	bool InitiateEnterVehicle(AActor* VehicleActor);

	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	void InitiateExitVehicle();

	/** IRajasthanInteractableInterface Implementation */
	virtual FText GetInteractionPrompt_Implementation(APawn* Interactor) override;
	virtual bool CanInteract_Implementation(APawn* Interactor) override;
	virtual bool PerformInteraction_Implementation(APawn* Interactor) override;

protected:
	UFUNCTION()
	void OnPlayerDied(AActor* Killer);
};
