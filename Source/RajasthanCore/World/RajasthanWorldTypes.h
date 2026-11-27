// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "RajasthanWorldTypes.generated.h"

UENUM(BlueprintType)
enum class EJaipurDistrict : uint8
{
	PinkCityCore UMETA(DisplayName = "Pink City Core (Hawa Mahal & City Palace)"),
	JohariBazaar UMETA(DisplayName = "Johari Bazaar (Jewelry & Hawala Hub)"),
	BapuBazaar UMETA(DisplayName = "Bapu Bazaar (Textile & Merchant Arcades)"),
	MIRoad UMETA(DisplayName = "MI Road (Commercial Arterial Avenue)"),
	AmerFortress UMETA(DisplayName = "Amer Fortress & Aravalli Pass"),
	JalMahalLake UMETA(DisplayName = "Jal Mahal (Man Sagar Lakefront)"),
	SindhiCamp UMETA(DisplayName = "Sindhi Camp (Interstate Bus Terminal)"),
	JaipurJunction UMETA(DisplayName = "Jaipur Junction (Railway & Yards)"),
	BypassHighway UMETA(DisplayName = "NH48 Bypass Highway & Flyovers"),
	TharOutskirts UMETA(DisplayName = "Thar Outskirts (Arid Dunes & Badlands)")
};

UENUM(BlueprintType)
enum class EJaipurPOIType : uint8
{
	Landmark UMETA(DisplayName = "Historical Landmark"),
	Safehouse UMETA(DisplayName = "Safehouse / Player Flat"),
	ChopShopGarage UMETA(DisplayName = "Underworld Garage & Chop Shop"),
	PetrolPump UMETA(DisplayName = "Petrol Pump & Convenience Store"),
	Hospital UMETA(DisplayName = "Hospital / Medical Center"),
	PoliceStation UMETA(DisplayName = "Police Station (Kotwali)"),
	JewelryStore UMETA(DisplayName = "Jewelry Store / Black Market"),
	DhabaRestaurant UMETA(DisplayName = "Highway Dhaba / Chai Stall"),
	MissionTrigger UMETA(DisplayName = "Story Mission Contact"),
	HiddenCache UMETA(DisplayName = "Smuggler Weapon / Cash Cache")
};

USTRUCT(BlueprintType)
struct RAJASTHANCORE_API FRajasthanPOIData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	FName POIID = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	EJaipurDistrict District = EJaipurDistrict::PinkCityCore;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	EJaipurPOIType POIType = EJaipurPOIType::Landmark;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	FVector2D MapUV = FVector2D(0.5f, 0.5f); // 0.0 to 1.0 on world map texture

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	bool bDiscovered = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	bool bHasInterior = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "POI")
	FName InteriorPortalTag = NAME_None;
};

USTRUCT(BlueprintType)
struct RAJASTHANCORE_API FRajasthanRoadNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	int32 NodeID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	FVector Location = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	TArray<int32> ConnectedNodeIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	float SpeedLimitKmph = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	int32 Lanes = 2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	bool bIsFlyover = false;
};

USTRUCT(BlueprintType)
struct RAJASTHANCORE_API FRajasthanGPSRoute
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GPS")
	bool bHasValidRoute = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GPS")
	float TotalDistanceMeters = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GPS")
	float EstimatedDriveTimeSec = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GPS")
	TArray<FVector> Waypoints;
};
