// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanMinimapWidget.h"

URajasthanMinimapWidget::URajasthanMinimapWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bRequiresCursor = false;
	bPausesGameWhileActive = false;
	ZoomFactor = 1.0f;

	// Populate initial Rajasthan landmarks
	FRajasthanMapBlip FortBlip;
	FortBlip.BlipID = FName("Mehrangarh");
	FortBlip.BlipType = ERajasthanMapBlipType::Landmark;
	FortBlip.WorldCoordinates = FVector2D(120000.0f, 40000.0f);
	FortBlip.BlipLabel = FText::FromString(TEXT("Mehrangarh Citadel"));
	ActiveBlips.Add(FortBlip);

	FRajasthanMapBlip GarageBlip;
	GarageBlip.BlipID = FName("JodhpurGarage");
	GarageBlip.BlipType = ERajasthanMapBlipType::Garage;
	GarageBlip.WorldCoordinates = FVector2D(124000.0f, 43000.0f);
	GarageBlip.BlipLabel = FText::FromString(TEXT("Choudhary Motors & Armor"));
	ActiveBlips.Add(GarageBlip);

	FRajasthanMapBlip ArmsBlip;
	ArmsBlip.BlipID = FName("ArmsShop1");
	ArmsBlip.BlipType = ERajasthanMapBlipType::WeaponShop;
	ArmsBlip.WorldCoordinates = FVector2D(126000.0f, 46000.0f);
	ArmsBlip.BlipLabel = FText::FromString(TEXT("Desi Black Market Depot"));
	ActiveBlips.Add(ArmsBlip);
}

void URajasthanMinimapWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void URajasthanMinimapWidget::UpdatePlayerTracking(const FVector2D& WorldPosition, float CompassRotationDegrees)
{
	PlayerWorldPos = WorldPosition;
	PlayerCompassAngle = CompassRotationDegrees;
}

void URajasthanMinimapWidget::AddOrUpdateBlip(const FRajasthanMapBlip& Blip)
{
	for (int32 i = 0; i < ActiveBlips.Num(); ++i)
	{
		if (ActiveBlips[i].BlipID == Blip.BlipID)
		{
			ActiveBlips[i] = Blip;
			return;
		}
	}
	ActiveBlips.Add(Blip);
}

void URajasthanMinimapWidget::RemoveBlip(FName BlipID)
{
	ActiveBlips.RemoveAll([BlipID](const FRajasthanMapBlip& Item) {
		return Item.BlipID == BlipID;
	});
}

void URajasthanMinimapWidget::SetMinimapZoom(float InZoomFactor)
{
	ZoomFactor = FMath::Clamp(InZoomFactor, 0.5f, 2.5f);
}
