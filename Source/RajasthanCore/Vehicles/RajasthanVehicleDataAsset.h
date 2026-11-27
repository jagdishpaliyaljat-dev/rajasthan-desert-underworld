// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Vehicles/RajasthanVehicleTypes.h"
#include "RajasthanVehicleDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FRajasthanVehicleDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	FName VehicleID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	ERajasthanVehicleCategory Category;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	FText Subtitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	FRajasthanVehiclePerformanceData Specs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	float FuelCapacityLiters = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	float MileageKmPerLiter = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	int64 PriceRupees = 1000000;
};

/**
 * Data Asset containing the definitive 19-vehicle roster for Rajasthan
 */
UCLASS(BlueprintType)
class RAJASTHANCORE_API URajasthanVehicleDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URajasthanVehicleDataAsset();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicles")
	TArray<FRajasthanVehicleDefinition> VehicleRoster;

	UFUNCTION(BlueprintPure, Category = "Vehicles")
	bool FindVehicleByID(FName ID, FRajasthanVehicleDefinition& OutDef) const;
};
