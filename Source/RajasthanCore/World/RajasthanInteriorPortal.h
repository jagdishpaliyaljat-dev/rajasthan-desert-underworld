// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/RajasthanInteractableInterface.h"
#include "RajasthanInteriorPortal.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EJaipurInteriorType : uint8
{
	SafehouseHaveli UMETA(DisplayName = "Protagonist Haveli Flat"),
	JewelryStoreVault UMETA(DisplayName = "Johari Jewelry & Hawala Vault"),
	ChaiStallDhaba UMETA(DisplayName = "Bapu Bazaar Chai & Dhaba"),
	ChopShopGarage UMETA(DisplayName = "Marwar Tuning & Chop Shop"),
	PetrolPumpStore UMETA(DisplayName = "Highway Petrol Pump Mini-Mart"),
	PoliceStationLockup UMETA(DisplayName = "Central Kotwali Police Lockup"),
	AmerFortressCellar UMETA(DisplayName = "Amer Ancient Citadel Vault")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerEnteredInterior, EJaipurInteriorType, InteriorType, bool, bIsEntering);

/**
 * Interactive Portal Actor for Seamless Enterable Building Interiors
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanInteriorPortal : public AActor, public IRajasthanInteractableInterface
{
	GENERATED_BODY()

public:
	ARajasthanInteriorPortal();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> TriggerZone;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
	EJaipurInteriorType InteriorType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
	FText BuildingName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
	FTransform InteriorSpawnTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
	FTransform ExteriorExitTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
	bool bIsExitPortal;

	UPROPERTY(BlueprintAssignable, Category = "Interior|Events")
	FOnPlayerEnteredInterior OnPlayerTransition;

	/** IRajasthanInteractableInterface Implementation */
	virtual FText GetInteractionPrompt_Implementation(APawn* Interactor) override;
	virtual bool CanInteract_Implementation(APawn* Interactor) override;
	virtual bool PerformInteraction_Implementation(APawn* Interactor) override;

protected:
	void ExecuteTransition(APawn* Interactor);
};
