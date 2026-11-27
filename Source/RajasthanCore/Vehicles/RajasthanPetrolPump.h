// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/RajasthanInteractableInterface.h"
#include "RajasthanPetrolPump.generated.h"

class UStaticMeshComponent;
class USphereComponent;

/**
 * Interactive Petrol Pump Station Actor for refueling vehicles and charging player cash
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanPetrolPump : public AActor, public IRajasthanInteractableInterface
{
	GENERATED_BODY()

public:
	ARajasthanPetrolPump();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PetrolPump")
	TObjectPtr<UStaticMeshComponent> PumpMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PetrolPump")
	TObjectPtr<USphereComponent> RefuelProximitySphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PetrolPump")
	float PricePerLiterRupees = 105.0f; // Rajasthan Diesel/Petrol rate

	/** IRajasthanInteractableInterface Implementation */
	virtual FText GetInteractionPrompt_Implementation(APawn* Interactor) override;
	virtual bool CanInteract_Implementation(APawn* Interactor) override;
	virtual bool PerformInteraction_Implementation(APawn* Interactor) override;
};
