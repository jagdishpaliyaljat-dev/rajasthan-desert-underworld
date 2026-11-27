// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanHUDWidget.generated.h"

class URajasthanMinimapWidget;

/**
 * AAA In-Game HUD for Rajasthan: The Desert Underworld
 * Displays player vitals, weapons, wanted stars, economy, mission objectives, and vehicle dashboard.
 */
UCLASS()
class RAJASTHANCORE_API URajasthanHUDWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanHUDWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	// Dynamic Data Updaters
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD")
	void UpdatePlayerVitals(float Health, float MaxHealth, float Armor, float MaxArmor, float Stamina, float MaxStamina);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD")
	void UpdateWeaponInfo(const FText& WeaponName, int32 ClipAmmo, int32 ReserveAmmo);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD")
	void UpdateCashBalance(int64 NewBalance);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD")
	void UpdateWantedStars(int32 Stars);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD")
	void UpdateMissionObjective(const FText& ObjectiveTitle, const FText& ObjectiveDescription);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD")
	void UpdateWorldInfo(const FString& LocationName, const FString& FormattedTime);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD")
	void UpdateVehicleDashboard(bool bInVehicle, float SpeedKmh, float FuelPercent, float DamagePercent);

	// Touch Controls Interaction Handlers
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD|Mobile")
	void OnTouchJumpPressed();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD|Mobile")
	void OnTouchSprintPressed();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD|Mobile")
	void OnTouchInteractPressed();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD|Mobile")
	void OnTouchAttackPressed();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD|Mobile")
	void OnTouchVehicleEnterExitPressed();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|HUD|Mobile")
	void OnTouchPhonePressed();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	float CurrentHealthPercent = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	float CurrentArmorPercent = 0.5f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	float CurrentStaminaPercent = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	FText ActiveWeaponName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	int32 ActiveClipAmmo = 30;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	int32 ActiveReserveAmmo = 120;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	int64 DisplayCashBalance = 50000;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	int32 DisplayWantedLevel = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	FText ActiveMissionTitle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	FText ActiveMissionObjective;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	FString CurrentLocationName = TEXT("Jodhpur - Old City");

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	FString CurrentTimeString = TEXT("12:00 PM");

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	bool bIsInVehicle = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	float VehicleSpeedKmh = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	float VehicleFuelPercent = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD")
	float VehicleDamagePercent = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|HUD|Mobile")
	bool bShowMobileTouchHUD = true;
};
