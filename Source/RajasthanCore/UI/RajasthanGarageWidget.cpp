// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanGarageWidget.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "Economy/RajasthanEconomySubsystem.h"
#include "Game/RajasthanGameInstance.h"

URajasthanGarageWidget::URajasthanGarageWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bPausesGameWhileActive = true;
	bRequiresCursor = true;

	auto AddVeh = [this](FName ID, const TCHAR* Name, const TCHAR* Cat, float Speed, float Accel, float Handling, float Armor, int64 Price, FLinearColor Color) {
		FRajasthanGarageVehicle V;
		V.VehicleID = ID;
		V.VehicleName = FText::FromString(Name);
		V.VehicleCategory = FText::FromString(Cat);
		V.TopSpeedKmh = Speed;
		V.Acceleration0To100 = Accel;
		V.HandlingRating = Handling;
		V.ArmorConditionPercent = Armor;
		V.PriceRupees = Price;
		V.bIsUnlocked = true;
		V.VehicleColor = Color;
		GarageVehicles.Add(V);
	};

	AddVeh(FName("Thar4x4"), TEXT("Mahindra Thar 4x4 Desert Edition"), TEXT("Off-Road 4WD"), 165.0f, 8.2f, 8.5f, 1.0f, 1800000, FLinearColor(0.8f, 0.4f, 0.1f));
	AddVeh(FName("Bullet350"), TEXT("Royal Enfield Bullet 350 Classic"), TEXT("Cruiser Motorcycle"), 135.0f, 9.5f, 9.0f, 0.7f, 220000, FLinearColor(0.1f, 0.1f, 0.1f));
	AddVeh(FName("ScorpioCartel"), TEXT("Scorpio Cartel Highway Interceptor"), TEXT("Heavy Armored SUV"), 185.0f, 7.1f, 7.8f, 1.0f, 2500000, FLinearColor(0.05f, 0.05f, 0.05f));
	AddVeh(FName("Hayabusa"), TEXT("Suzuki Hayabusa Highway Superbike"), TEXT("Sport Motorcycle"), 299.0f, 3.2f, 9.8f, 0.5f, 1900000, FLinearColor(0.9f, 0.1f, 0.1f));
}

void URajasthanGarageWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void URajasthanGarageWidget::SelectVehicle(int32 Index)
{
	if (GarageVehicles.IsValidIndex(Index))
	{
		SelectedVehicleIndex = Index;
		PlayUISound(ERajasthanUISoundType::TabSwitch);
		TriggerHapticFeedback(1);
	}
}

void URajasthanGarageWidget::NextVehicle()
{
	if (GarageVehicles.Num() > 0)
	{
		SelectVehicle((SelectedVehicleIndex + 1) % GarageVehicles.Num());
	}
}

void URajasthanGarageWidget::PreviousVehicle()
{
	if (GarageVehicles.Num() > 0)
	{
		int32 Prev = SelectedVehicleIndex - 1;
		if (Prev < 0) Prev = GarageVehicles.Num() - 1;
		SelectVehicle(Prev);
	}
}

void URajasthanGarageWidget::ApplyUpgrade(FName UpgradeType)
{
	PlayUISound(ERajasthanUISoundType::SuccessTone);
	TriggerHapticFeedback(2);

	if (GarageVehicles.IsValidIndex(SelectedVehicleIndex))
	{
		if (UpgradeType == FName("Armor"))
		{
			GarageVehicles[SelectedVehicleIndex].ArmorConditionPercent = 1.25f;
		}
		else if (UpgradeType == FName("Turbo"))
		{
			GarageVehicles[SelectedVehicleIndex].TopSpeedKmh += 20.0f;
		}
	}
}

void URajasthanGarageWidget::SetVehiclePaintColor(FLinearColor NewColor)
{
	if (GarageVehicles.IsValidIndex(SelectedVehicleIndex))
	{
		GarageVehicles[SelectedVehicleIndex].VehicleColor = NewColor;
		PlayUISound(ERajasthanUISoundType::ButtonClick);
	}
}

void URajasthanGarageWidget::SpawnSelectedVehicle()
{
	PlayUISound(ERajasthanUISoundType::SuccessTone);
	TriggerHapticFeedback(3);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			FText VehName = GarageVehicles.IsValidIndex(SelectedVehicleIndex) ? 
				GarageVehicles[SelectedVehicleIndex].VehicleName : FText::FromString(TEXT("Vehicle"));

			UIMgr->ShowNotification(FText::FromString(TEXT("VEHICLE DELIVERED")), 
				FText::Format(FText::FromString(TEXT("{0} has been delivered to your coordinates.")), VehName), 1, 4.0f);
			UIMgr->SetUIMode(ERajasthanUIMode::GameplayHUD);
		}
	}
}

void URajasthanGarageWidget::OnBackClicked()
{
	PlayUISound(ERajasthanUISoundType::MenuClose);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(UIMgr->GetPreviousUIMode());
		}
	}
}
