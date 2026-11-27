// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RajasthanVehicleInteractionComponent.generated.h"

class APawn;
class APlayerController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDriverStateChanged, APawn*, DriverPawn);

/**
 * Handles seamless player entry, exit, seat attachment, and controller possession
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehicleInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehicleInteractionComponent();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Interaction")
	bool EnterDriverSeat(APawn* InPawn);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Interaction")
	bool ExitDriverSeat();

	UFUNCTION(BlueprintPure, Category = "Vehicle|Interaction")
	bool CanPawnEnter(APawn* InPawn) const;

	UFUNCTION(BlueprintPure, Category = "Vehicle|Interaction")
	bool HasDriver() const { return CurrentDriver != nullptr; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Interaction")
	APawn* GetCurrentDriver() const { return CurrentDriver; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Vehicle|Interaction")
	bool bIsLocked = false;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnDriverStateChanged OnDriverChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Interaction")
	TObjectPtr<APawn> CurrentDriver = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Interaction")
	TObjectPtr<APlayerController> CachedController = nullptr;
};
