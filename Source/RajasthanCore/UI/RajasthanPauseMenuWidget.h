// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanPauseMenuWidget.generated.h"

/**
 * AAA Pause Menu for Rajasthan: The Desert Underworld
 */
UCLASS()
class RAJASTHANCORE_API URajasthanPauseMenuWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanPauseMenuWidget(const FObjectInitializer& ObjectInitializer);

	// Pause Menu Action Handlers
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnResumeClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnMapClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnMissionsClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnCharacterClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnInventoryClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnVehiclesClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnStatisticsClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnSettingsClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnSaveGameClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Pause")
	void OnMainMenuClicked();
};
