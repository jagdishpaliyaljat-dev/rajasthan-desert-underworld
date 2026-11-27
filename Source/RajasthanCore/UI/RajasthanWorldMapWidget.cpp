// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanWorldMapWidget.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "World/RajasthanWorldSubsystem.h"
#include "Engine/World.h"

URajasthanWorldMapWidget::URajasthanWorldMapWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bPausesGameWhileActive = true;
	bRequiresCursor = true;

	auto AddCity = [this](FName ID, const TCHAR* Name, float X, float Y, const TCHAR* Lore) {
		FRajasthanCityRegion Region;
		Region.RegionID = ID;
		Region.RegionName = FText::FromString(Name);
		Region.CenterCoordinates = FVector2D(X, Y);
		Region.bIsDiscovered = true;
		Region.LoreDescription = FText::FromString(Lore);
		CityRegions.Add(Region);
	};

	AddCity(FName("Jodhpur"), TEXT("Jodhpur (Sun City)"), 120000.0f, 40000.0f, TEXT("Blue city citadel, heart of the desert weapon smuggling syndicates."));
	AddCity(FName("Jaipur"), TEXT("Jaipur (Pink City)"), 240000.0f, 95000.0f, TEXT("Bustling royal capital, home of corporate cartels and luxury penthouses."));
	AddCity(FName("Jaisalmer"), TEXT("Jaisalmer (Golden Fortress)"), -40000.0f, 85000.0f, TEXT("Extreme western border town, sand dunes and cross-border convoy runs."));
	AddCity(FName("Udaipur"), TEXT("Udaipur (City of Lakes)"), 110000.0f, -60000.0f, TEXT("Lakeside palaces, black-market boat races and luxury underground auctions."));
	AddCity(FName("Bikaner"), TEXT("Bikaner (Desert Red Fort)"), 100000.0f, 130000.0f, TEXT("Desert highway intersections, truck convoy terminals and arms depots."));
	AddCity(FName("Kota"), TEXT("Kota (Chambal Ravines)"), 270000.0f, -30000.0f, TEXT("Industrial plants and rugged ravine hideouts for notorious highwaymen."));
	AddCity(FName("Ajmer"), TEXT("Ajmer (Central Crossroads)"), 180000.0f, 50000.0f, TEXT("Historic transport hub connecting all major highway arteries."));
	AddCity(FName("Pushkar"), TEXT("Pushkar (Sacred Oasis)"), 170000.0f, 58000.0f, TEXT("Desert dunes, crowded camel fairs, and covert espionage meetups."));
	AddCity(FName("MountAbu"), TEXT("Mount Abu (Aravali Heights)"), 30000.0f, -90000.0f, TEXT("Highest hill retreat in Rajasthan, narrow mountain switchbacks and hideouts."));
}

void URajasthanWorldMapWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void URajasthanWorldMapWidget::SetGPSWaypoint(const FVector2D& TargetLocation)
{
	bHasWaypoint = true;
	ActiveWaypoint = TargetLocation;
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(1);

	if (UWorld* World = GetWorld())
	{
		if (URajasthanWorldSubsystem* WorldSub = World->GetSubsystem<URajasthanWorldSubsystem>())
		{
			// Convert Map UV to 3D World space and calculate road network route
			const FVector WorldTarget = WorldSub->MapUVToWorldLocation(TargetLocation);
			WorldSub->SetGPSDestination(WorldTarget);
		}
	}
}

void URajasthanWorldMapWidget::ClearGPSWaypoint()
{
	bHasWaypoint = false;
	PlayUISound(ERajasthanUISoundType::ButtonClick);

	if (UWorld* World = GetWorld())
	{
		if (URajasthanWorldSubsystem* WorldSub = World->GetSubsystem<URajasthanWorldSubsystem>())
		{
			WorldSub->ClearGPSDestination();
		}
	}
}

void URajasthanWorldMapWidget::FocusOnRegion(FName RegionID)
{
	for (const auto& Region : CityRegions)
	{
		if (Region.RegionID == RegionID)
		{
			MapPanOffset = Region.CenterCoordinates;
			MapZoomLevel = 1.5f;
			PlayUISound(ERajasthanUISoundType::TabSwitch);
			break;
		}
	}
}

void URajasthanWorldMapWidget::OnCloseMapClicked()
{
	PlayUISound(ERajasthanUISoundType::MenuClose);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::GameplayHUD);
		}
	}
}
