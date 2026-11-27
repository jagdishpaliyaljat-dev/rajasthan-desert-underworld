// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RajasthanVehicleCustomizationComponent.generated.h"

USTRUCT(BlueprintType)
struct FRajasthanVehicleCustomizationData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	FLinearColor PrimaryColor = FLinearColor(0.85f, 0.45f, 0.1f); // Thar Saffron

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	FLinearColor SecondaryColor = FLinearColor(0.1f, 0.1f, 0.1f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	int32 EngineTuneTier = 0; // 0: Stock, 1: Stage 1 (+10%), 2: Stage 2 (+20%), 3: Desert Turbo (+35%)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	int32 ArmorTier = 0; // 0: Stock, 1: Reinforced (+25%), 2: Ballistic Cartel (+50%)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	int32 SuspensionTier = 0; // 0: City, 1: Off-Road Lift, 2: Heavy Rally

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	int32 HornSoundID = 0; // 0: Stock, 1: Truck Musical Horn, 2: Cartel Siren
};

/**
 * Garage Customization Component managing tuning upgrades and persistent styling
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehicleCustomizationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehicleCustomizationComponent();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Customization")
	void ApplyCustomization(const FRajasthanVehicleCustomizationData& NewData);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Customization")
	void SetPrimaryColor(FLinearColor Color);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Customization")
	void UpgradeEngine();

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Customization")
	void UpgradeArmor();

	UFUNCTION(BlueprintPure, Category = "Vehicle|Customization")
	FRajasthanVehicleCustomizationData GetCustomizationData() const { return ActiveCustomization; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Customization")
	FRajasthanVehicleCustomizationData ActiveCustomization;
};
