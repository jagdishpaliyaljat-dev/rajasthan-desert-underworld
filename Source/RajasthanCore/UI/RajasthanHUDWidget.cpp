// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanHUDWidget.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "Game/RajasthanGameInstance.h"
#include "Player/RajasthanPlayerController.h"
#include "Player/RajasthanCharacter.h"

URajasthanHUDWidget::URajasthanHUDWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bRequiresCursor = false;
	bPausesGameWhileActive = false;
	ActiveWeaponName = FText::FromString(TEXT("Desi Katta .315"));
	ActiveMissionTitle = FText::FromString(TEXT("Chapter 1: The Thar Syndicate"));
	ActiveMissionObjective = FText::FromString(TEXT("Meet Vikram Singhania at Mehrangarh Footprints"));
}

void URajasthanHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void URajasthanHUDWidget::UpdatePlayerVitals(float Health, float MaxHealth, float Armor, float MaxArmor, float Stamina, float MaxStamina)
{
	CurrentHealthPercent = FMath::Clamp(MaxHealth > 0.0f ? Health / MaxHealth : 0.0f, 0.0f, 1.0f);
	CurrentArmorPercent = FMath::Clamp(MaxArmor > 0.0f ? Armor / MaxArmor : 0.0f, 0.0f, 1.0f);
	CurrentStaminaPercent = FMath::Clamp(MaxStamina > 0.0f ? Stamina / MaxStamina : 0.0f, 0.0f, 1.0f);
}

void URajasthanHUDWidget::UpdateWeaponInfo(const FText& WeaponName, int32 ClipAmmo, int32 ReserveAmmo)
{
	ActiveWeaponName = WeaponName;
	ActiveClipAmmo = ClipAmmo;
	ActiveReserveAmmo = ReserveAmmo;
}

void URajasthanHUDWidget::UpdateCashBalance(int64 NewBalance)
{
	DisplayCashBalance = NewBalance;
}

void URajasthanHUDWidget::UpdateWantedStars(int32 Stars)
{
	if (DisplayWantedLevel != Stars && Stars > 0)
	{
		PlayUISound(ERajasthanUISoundType::WantedStarAlert);
		TriggerHapticFeedback(Stars);
	}
	DisplayWantedLevel = FMath::Clamp(Stars, 0, 5);
}

void URajasthanHUDWidget::UpdateMissionObjective(const FText& ObjectiveTitle, const FText& ObjectiveDescription)
{
	ActiveMissionTitle = ObjectiveTitle;
	ActiveMissionObjective = ObjectiveDescription;
	PlayUISound(ERajasthanUISoundType::SuccessTone);
}

void URajasthanHUDWidget::UpdateWorldInfo(const FString& LocationName, const FString& FormattedTime)
{
	CurrentLocationName = LocationName;
	CurrentTimeString = FormattedTime;
}

void URajasthanHUDWidget::UpdateVehicleDashboard(bool bInVehicle, float SpeedKmh, float FuelPercent, float DamagePercent)
{
	bIsInVehicle = bInVehicle;
	VehicleSpeedKmh = FMath::Max(0.0f, SpeedKmh);
	VehicleFuelPercent = FMath::Clamp(FuelPercent, 0.0f, 1.0f);
	VehicleDamagePercent = FMath::Clamp(DamagePercent, 0.0f, 1.0f);
}

void URajasthanHUDWidget::OnTouchJumpPressed()
{
	TriggerHapticFeedback(1);
	if (APlayerController* PC = GetOwningPlayer())
	{
		if (ACharacter* Char = PC->GetCharacter())
		{
			Char->Jump();
		}
	}
}

void URajasthanHUDWidget::OnTouchSprintPressed()
{
	TriggerHapticFeedback(1);
}

void URajasthanHUDWidget::OnTouchInteractPressed()
{
	TriggerHapticFeedback(1);
}

void URajasthanHUDWidget::OnTouchAttackPressed()
{
	TriggerHapticFeedback(2);
}

void URajasthanHUDWidget::OnTouchVehicleEnterExitPressed()
{
	TriggerHapticFeedback(2);
}

void URajasthanHUDWidget::OnTouchPhonePressed()
{
	TriggerHapticFeedback(1);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->ToggleSmartphone();
		}
	}
}
