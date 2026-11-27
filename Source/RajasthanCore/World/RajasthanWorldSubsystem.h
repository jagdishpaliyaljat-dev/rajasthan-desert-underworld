// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "World/RajasthanWorldTypes.h"
#include "World/RajasthanRoadNetwork.h"
#include "RajasthanWorldSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDistrictChangedEvent, EJaipurDistrict, NewDistrict, FText, DistrictName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPOIDiscoveredEvent, FName, POIID, FText, DisplayName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGPSRouteUpdatedEvent, const FRajasthanGPSRoute&, Route);

/**
 * World Subsystem managing the Jaipur Open World simulation, POIs, GPS, and Map Projections
 */
UCLASS()
class RAJASTHANCORE_API URajasthanWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	URajasthanWorldSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Coordinate transformation: 3D World (cm) to 2D Map UV (0.0 to 1.0) */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Map")
	FVector2D WorldLocationToMapUV(const FVector& WorldPos) const;

	/** Coordinate transformation: 2D Map UV (0.0 to 1.0) to 3D World (cm) */
	UFUNCTION(BlueprintPure, Category = "Jaipur|Map")
	FVector MapUVToWorldLocation(const FVector2D& MapUV) const;

	/** Sets GPS target destination and calculates optimal road route */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|GPS")
	bool SetGPSDestination(const FVector& DestinationLocation);

	/** Clears active GPS destination */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|GPS")
	void ClearGPSDestination();

	/** Discovers a landmark or secret cache */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|POI")
	void DiscoverPOI(FName POIID);

	/** Updates player location to detect district crossing */
	UFUNCTION(BlueprintCallable, Category = "Jaipur|World")
	void UpdatePlayerLocation(const FVector& PlayerPos);

	UFUNCTION(BlueprintPure, Category = "Jaipur|District")
	EJaipurDistrict GetCurrentDistrict() const { return ActiveDistrict; }

	UFUNCTION(BlueprintPure, Category = "Jaipur|POI")
	const TArray<FRajasthanPOIData>& GetAllPOIs() const { return POIRegistry; }

	UFUNCTION(BlueprintPure, Category = "Jaipur|Roads")
	URajasthanRoadNetwork* GetRoadNetwork() const { return RoadNetwork; }

	UPROPERTY(BlueprintAssignable, Category = "Jaipur|Events")
	FOnDistrictChangedEvent OnDistrictChanged;

	UPROPERTY(BlueprintAssignable, Category = "Jaipur|Events")
	FOnPOIDiscoveredEvent OnPOIDiscovered;

	UPROPERTY(BlueprintAssignable, Category = "Jaipur|Events")
	FOnGPSRouteUpdatedEvent OnGPSRouteUpdated;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jaipur")
	TArray<FRajasthanPOIData> POIRegistry;

	UPROPERTY(Transient)
	TObjectPtr<URajasthanRoadNetwork> RoadNetwork;

	EJaipurDistrict ActiveDistrict;
	FVector ActiveGPSDestination;
	bool bHasActiveGPS;

	// World bounds for Map UV projection: Extents 12km x 12km (1,200,000 cm)
	const float WorldBoundMinX = -1000000.0f;
	const float WorldBoundMaxX = 200000.0f;
	const float WorldBoundMinY = -500000.0f;
	const float WorldBoundMaxY = 700000.0f;

	void RegisterJaipurPOIs();
};
