// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanGarageWidget.generated.h"

USTRUCT(BlueprintType)
struct FRajasthanGarageVehicle
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	FName VehicleID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	FText VehicleName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	FText VehicleCategory;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	float TopSpeedKmh = 160.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	float Acceleration0To100 = 7.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	float HandlingRating = 8.0f; // 1.0 to 10.0

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	float ArmorConditionPercent = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	int64 PriceRupees = 1500000;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	bool bIsUnlocked = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
	FLinearColor VehicleColor = FLinearColor::Red;
};

/**
 * AAA Garage and Vehicle Customization Interface
 */
UCLASS()
class RAJASTHANCORE_API URajasthanGarageWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanGarageWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Garage")
	void SelectVehicle(int32 Index);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Garage")
	void NextVehicle();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Garage")
	void PreviousVehicle();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Garage")
	void ApplyUpgrade(FName UpgradeType); // e.g. "Armor", "Turbo", "Tires"

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Garage")
	void SetVehiclePaintColor(FLinearColor NewColor);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Garage")
	void SpawnSelectedVehicle();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Garage")
	void OnBackClicked();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Garage")
	TArray<FRajasthanGarageVehicle> GarageVehicles;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Garage")
	int32 SelectedVehicleIndex = 0;
};
