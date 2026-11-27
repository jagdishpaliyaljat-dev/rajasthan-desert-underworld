// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player/RajasthanInteractableInterface.h"
#include "RajasthanVehicleComponent.generated.h"

class APawn;

UENUM(BlueprintType)
enum class ERajasthanVehicleType : uint8
{
	Sedan UMETA(DisplayName = "City Sedan / Taxi"),
	SUV UMETA(DisplayName = "Desert Mahindra SUV"),
	Truck UMETA(DisplayName = "Tata Highway Truck"),
	AutoRickshaw UMETA(DisplayName = "Three-Wheeler Auto"),
	Motorcycle UMETA(DisplayName = "Royal Enfield Bullet")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleDriverChanged, APawn*, NewDriver);

/**
 * Modular Vehicle Management Component for Cars, Trucks, and Bikes in Rajasthan
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehicleComponent : public UActorComponent, public IRajasthanInteractableInterface
{
	GENERATED_BODY()

public:
	URajasthanVehicleComponent();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle")
	ERajasthanVehicleType VehicleType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle")
	float MaxSpeedKmph;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Vehicle|Health")
	float MaxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Health")
	float CurrentHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
	TObjectPtr<APawn> CurrentDriver;

	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	bool RequestEnter(APawn* InPawn);

	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	bool RequestExit(APawn* InPawn);

	UFUNCTION(BlueprintPure, Category = "Vehicle")
	bool HasDriver() const { return CurrentDriver != nullptr; }

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnVehicleDriverChanged OnDriverChanged;

	/** IRajasthanInteractableInterface Implementation */
	virtual FText GetInteractionPrompt_Implementation(APawn* Interactor) override;
	virtual bool CanInteract_Implementation(APawn* Interactor) override;
	virtual bool PerformInteraction_Implementation(APawn* Interactor) override;
};
