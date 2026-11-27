// Copyright Epic Games, Inc. All Rights Reserved.

#include "World/RajasthanWorldSubsystem.h"

URajasthanWorldSubsystem::URajasthanWorldSubsystem()
	: RoadNetwork(nullptr)
	, ActiveDistrict(EJaipurDistrict::PinkCityCore)
	, ActiveGPSDestination(FVector::ZeroVector)
	, bHasActiveGPS(false)
{
}

void URajasthanWorldSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	RoadNetwork = NewObject<URajasthanRoadNetwork>(this, TEXT("JaipurRoadNetwork"));
	RegisterJaipurPOIs();

	UE_LOG(LogTemp, Log, TEXT("RajasthanWorldSubsystem: Jaipur Open World online with %d POIs and Road Graph."), POIRegistry.Num());
}

void URajasthanWorldSubsystem::Deinitialize()
{
	POIRegistry.Empty();
	RoadNetwork = nullptr;
	Super::Deinitialize();
}

void URajasthanWorldSubsystem::RegisterJaipurPOIs()
{
	POIRegistry.Empty();

	auto AddPOI = [this](FName ID, const FText& Name, const FText& Desc, EJaipurDistrict Dist, EJaipurPOIType Type, const FVector& Pos, bool bHasInt = false, FName PortalTag = NAME_None)
	{
		FRajasthanPOIData POI;
		POI.POIID = ID;
		POI.DisplayName = Name;
		POI.Description = Desc;
		POI.District = Dist;
		POI.POIType = Type;
		POI.WorldLocation = Pos;
		POI.MapUV = WorldLocationToMapUV(Pos);
		POI.bDiscovered = true;
		POI.bHasInterior = bHasInt;
		POI.InteriorPortalTag = PortalTag;
		POIRegistry.Add(POI);
	};

	// 1. Hawa Mahal (Palace of Winds)
	AddPOI(FName("POI_HawaMahal"), FText::FromString(TEXT("Hawa Mahal")), FText::FromString(TEXT("Iconic 1799 pink terracotta facade with 953 jharokha honeycomb windows.")), EJaipurDistrict::PinkCityCore, EJaipurPOIType::Landmark, FVector(0.0f, 0.0f, 0.0f));

	// 2. City Palace
	AddPOI(FName("POI_CityPalace"), FText::FromString(TEXT("City Palace")), FText::FromString(TEXT("Seat of the Maharaja of Jaipur featuring Chandra Mahal and courtyards.")), EJaipurDistrict::PinkCityCore, EJaipurPOIType::Landmark, FVector(-40000.0f, 40000.0f, 0.0f), true, FName("Portal_CityPalace"));

	// 3. Jantar Mantar
	AddPOI(FName("POI_JantarMantar"), FText::FromString(TEXT("Jantar Mantar")), FText::FromString(TEXT("UNESCO stone astronomical observatory and solar sundials.")), EJaipurDistrict::PinkCityCore, EJaipurPOIType::Landmark, FVector(-30000.0f, 15000.0f, 0.0f));

	// 4. Johari Bazaar
	AddPOI(FName("POI_JohariBazaar"), FText::FromString(TEXT("Johari Bazaar")), FText::FromString(TEXT("Famous gem & jewelry marketplace and underground hawala syndicate hubs.")), EJaipurDistrict::JohariBazaar, EJaipurPOIType::JewelryStore, FVector(0.0f, -120000.0f, 0.0f), true, FName("Portal_JewelryStore"));

	// 5. Bapu Bazaar
	AddPOI(FName("POI_BapuBazaar"), FText::FromString(TEXT("Bapu Bazaar")), FText::FromString(TEXT("Vibrant arcade bazaar renowned for Rajasthani textiles, mojaris and perfumes.")), EJaipurDistrict::BapuBazaar, EJaipurPOIType::DhabaRestaurant, FVector(-70000.0f, -120000.0f, 0.0f), true, FName("Portal_BapuBazaarDhaba"));

	// 6. MI Road (Commercial Spine)
	AddPOI(FName("POI_MIRoad"), FText::FromString(TEXT("MI Road Commercial Avenue")), FText::FromString(TEXT("Broad colonial arterial thoroughfare with cinema halls and banks.")), EJaipurDistrict::MIRoad, EJaipurPOIType::Landmark, FVector(-280000.0f, -150000.0f, 0.0f));

	// 7. Amer Fortress
	AddPOI(FName("POI_AmerFort"), FText::FromString(TEXT("Amer Fort")), FText::FromString(TEXT("Majestic hilltop citadel overlooking Maota Lake, stronghold of desert cartels.")), EJaipurDistrict::AmerFortress, EJaipurPOIType::Landmark, FVector(0.0f, 650000.0f, 15000.0f), true, FName("Portal_AmerFortressCellar"));

	// 8. Jal Mahal
	AddPOI(FName("POI_JalMahal"), FText::FromString(TEXT("Jal Mahal (Water Palace)")), FText::FromString(TEXT("Flooded architectural jewel standing peacefully in the center of Man Sagar Lake.")), EJaipurDistrict::JalMahalLake, EJaipurPOIType::Landmark, FVector(0.0f, 380000.0f, 2000.0f));

	// 9. Central Police Station (Kotwali)
	AddPOI(FName("POI_KotwaliPolice"), FText::FromString(TEXT("Central Kotwali Police Station")), FText::FromString(TEXT("Headquarters of Jaipur State Police Special Task Force.")), EJaipurDistrict::PinkCityCore, EJaipurPOIType::PoliceStation, FVector(50000.0f, -50000.0f, 0.0f), true, FName("Portal_PoliceStationLockup"));

	// 10. Underground Chop Shop
	AddPOI(FName("POI_ChopShop"), FText::FromString(TEXT("Marwar Tuning & Chop Shop")), FText::FromString(TEXT("Hidden garage specializing in vehicle modification and stolen VIN resetting.")), EJaipurDistrict::MIRoad, EJaipurPOIType::ChopShopGarage, FVector(-350000.0f, -180000.0f, 0.0f), true, FName("Portal_ChopShop"));

	// 11. Highway Petrol Pump
	AddPOI(FName("POI_PetrolPump"), FText::FromString(TEXT("Thar Highway Petrol Pump")), FText::FromString(TEXT("24/7 fuel stop, repair station, and convenience rest area on NH48.")), EJaipurDistrict::BypassHighway, EJaipurPOIType::PetrolPump, FVector(-650000.0f, -100000.0f, 0.0f), true, FName("Portal_PetrolPumpStore"));

	// 12. Protagonist Safehouse (Pink City Haveli)
	AddPOI(FName("POI_SafehouseHaveli"), FText::FromString(TEXT("Pink City Rooftop Safehouse")), FText::FromString(TEXT("Player headquarters with weapon stash, wardrobe wardrobe and surveillance monitors.")), EJaipurDistrict::PinkCityCore, EJaipurPOIType::Safehouse, FVector(-10000.0f, 20000.0f, 1200.0f), true, FName("Portal_PlayerSafehouse"));
}

FVector2D URajasthanWorldSubsystem::WorldLocationToMapUV(const FVector& WorldPos) const
{
	const float U = FMath::Clamp((WorldPos.X - WorldBoundMinX) / (WorldBoundMaxX - WorldBoundMinX), 0.0f, 1.0f);
	// Invert V so North corresponds to top of map (V = 0 at North)
	const float V = FMath::Clamp(1.0f - ((WorldPos.Y - WorldBoundMinY) / (WorldBoundMaxY - WorldBoundMinY)), 0.0f, 1.0f);
	return FVector2D(U, V);
}

FVector URajasthanWorldSubsystem::MapUVToWorldLocation(const FVector2D& MapUV) const
{
	const float X = WorldBoundMinX + (MapUV.X * (WorldBoundMaxX - WorldBoundMinX));
	const float Y = WorldBoundMinY + ((1.0f - MapUV.Y) * (WorldBoundMaxY - WorldBoundMinY));
	return FVector(X, Y, 0.0f);
}

bool URajasthanWorldSubsystem::SetGPSDestination(const FVector& DestinationLocation)
{
	if (!RoadNetwork)
	{
		return false;
	}

	ActiveGPSDestination = DestinationLocation;
	bHasActiveGPS = true;

	// In real play, Start Location comes from Player Character pawn
	const FVector PlayerPos = FVector::ZeroVector; 
	const FRajasthanGPSRoute Route = RoadNetwork->CalculateGPSRoute(PlayerPos, DestinationLocation);

	OnGPSRouteUpdated.Broadcast(Route);
	return Route.bHasValidRoute;
}

void URajasthanWorldSubsystem::ClearGPSDestination()
{
	bHasActiveGPS = false;
	FRajasthanGPSRoute EmptyRoute;
	EmptyRoute.bHasValidRoute = false;
	OnGPSRouteUpdated.Broadcast(EmptyRoute);
}

void URajasthanWorldSubsystem::DiscoverPOI(FName POIID)
{
	for (FRajasthanPOIData& POI : POIRegistry)
	{
		if (POI.POIID == POIID && !POI.bDiscovered)
		{
			POI.bDiscovered = true;
			OnPOIDiscovered.Broadcast(POI.POIID, POI.DisplayName);
			break;
		}
	}
}

void URajasthanWorldSubsystem::UpdatePlayerLocation(const FVector& PlayerPos)
{
	EJaipurDistrict NewDistrict = EJaipurDistrict::PinkCityCore;
	FText DistrictName = FText::FromString(TEXT("Pink City Core"));

	if (PlayerPos.Y > 500000.0f)
	{
		NewDistrict = EJaipurDistrict::AmerFortress;
		DistrictName = FText::FromString(TEXT("Amer Fortress"));
	}
	else if (PlayerPos.Y > 250000.0f)
	{
		NewDistrict = EJaipurDistrict::JalMahalLake;
		DistrictName = FText::FromString(TEXT("Jal Mahal"));
	}
	else if (PlayerPos.X < -700000.0f)
	{
		NewDistrict = EJaipurDistrict::TharOutskirts;
		DistrictName = FText::FromString(TEXT("Thar Desert Outskirts"));
	}
	else if (PlayerPos.X < -450000.0f)
	{
		NewDistrict = EJaipurDistrict::BypassHighway;
		DistrictName = FText::FromString(TEXT("NH48 Bypass Highway"));
	}
	else if (PlayerPos.X < -250000.0f)
	{
		NewDistrict = EJaipurDistrict::MIRoad;
		DistrictName = FText::FromString(TEXT("MI Road Commercial District"));
	}
	else if (PlayerPos.Y < -80000.0f)
	{
		NewDistrict = EJaipurDistrict::JohariBazaar;
		DistrictName = FText::FromString(TEXT("Johari Bazaar"));
	}

	if (ActiveDistrict != NewDistrict)
	{
		ActiveDistrict = NewDistrict;
		OnDistrictChanged.Broadcast(ActiveDistrict, DistrictName);
		UE_LOG(LogTemp, Log, TEXT("Player crossed into district: %s"), *DistrictName.ToString());
	}
}
