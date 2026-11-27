// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanMinimapWidget.generated.h"

UENUM(BlueprintType)
enum class ERajasthanMapBlipType : uint8
{
	Player UMETA(DisplayName = "Player Position"),
	MissionObjective UMETA(DisplayName = "Active Mission"),
	PoliceUnit UMETA(DisplayName = "Rajasthan Police"),
	WeaponShop UMETA(DisplayName = "Black Market Arms"),
	Garage UMETA(DisplayName = "Mod Shop / Garage"),
	PetrolPump UMETA(DisplayName = "Fuel Station"),
	Hospital UMETA(DisplayName = "Medical Center"),
	Landmark UMETA(DisplayName = "Fort / Palace Landmark")
};

USTRUCT(BlueprintType)
struct FRajasthanMapBlip
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minimap")
	FName BlipID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minimap")
	ERajasthanMapBlipType BlipType = ERajasthanMapBlipType::Landmark;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minimap")
	FVector2D WorldCoordinates = FVector2D::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minimap")
	FText BlipLabel;
};

/**
 * AAA Rotating Radar / Minimap for Rajasthan: The Desert Underworld
 */
UCLASS()
class RAJASTHANCORE_API URajasthanMinimapWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanMinimapWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Minimap")
	void UpdatePlayerTracking(const FVector2D& WorldPosition, float CompassRotationDegrees);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Minimap")
	void AddOrUpdateBlip(const FRajasthanMapBlip& Blip);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Minimap")
	void RemoveBlip(FName BlipID);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Minimap")
	void SetMinimapZoom(float InZoomFactor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Minimap")
	FVector2D PlayerWorldPos = FVector2D(125000.0f, 45000.0f);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Minimap")
	float PlayerCompassAngle = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Minimap")
	float ZoomFactor = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Minimap")
	TArray<FRajasthanMapBlip> ActiveBlips;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Minimap")
	bool bHasActiveGPSWaypoint = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Minimap")
	FVector2D ActiveGPSDestination = FVector2D::ZeroVector;
};
