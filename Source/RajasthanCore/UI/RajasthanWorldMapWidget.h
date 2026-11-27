// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "UI/RajasthanMinimapWidget.h"
#include "RajasthanWorldMapWidget.generated.h"

USTRUCT(BlueprintType)
struct FRajasthanCityRegion
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WorldMap")
	FName RegionID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WorldMap")
	FText RegionName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WorldMap")
	FVector2D CenterCoordinates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WorldMap")
	bool bIsDiscovered = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WorldMap")
	FText LoreDescription;
};

/**
 * AAA Interactive Full-Screen Rajasthan World Map
 * Covers major districts: Jaipur, Jodhpur, Udaipur, Jaisalmer, Bikaner, Kota, Ajmer, Pushkar, Mount Abu.
 */
UCLASS()
class RAJASTHANCORE_API URajasthanWorldMapWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanWorldMapWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|WorldMap")
	void SetGPSWaypoint(const FVector2D& TargetLocation);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|WorldMap")
	void ClearGPSWaypoint();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|WorldMap")
	void FocusOnRegion(FName RegionID);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|WorldMap")
	void OnCloseMapClicked();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|WorldMap")
	TArray<FRajasthanCityRegion> CityRegions;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|WorldMap")
	FVector2D MapPanOffset = FVector2D::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|WorldMap")
	float MapZoomLevel = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|WorldMap")
	bool bHasWaypoint = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|WorldMap")
	FVector2D ActiveWaypoint = FVector2D::ZeroVector;
};
