// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RajasthanVehicleFuelComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleFuelChanged, float, CurrentFuelLiters, float, CapacityLiters);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVehicleFuelEmpty);

/**
 * Fuel Component handling consumption, tank capacity, and petrol pump refueling
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehicleFuelComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehicleFuelComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Fuel")
	float Refuel(float Liters);

	UFUNCTION(BlueprintPure, Category = "Vehicle|Fuel")
	float GetFuelPercent() const { return FuelCapacityLiters > 0.0f ? CurrentFuelLiters / FuelCapacityLiters : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Fuel")
	bool IsTankEmpty() const { return CurrentFuelLiters <= 0.0f; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Vehicle|Fuel")
	float FuelCapacityLiters = 60.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Fuel")
	float CurrentFuelLiters = 60.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Vehicle|Fuel")
	float LitersPer100Km = 8.5f;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnVehicleFuelChanged OnFuelChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnVehicleFuelEmpty OnFuelEmpty;

protected:
	void ConsumeFuel(float DeltaTime);
};
