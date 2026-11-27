// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanMainMenuWidget.generated.h"

/**
 * AAA Cinematic Main Menu for Rajasthan: The Desert Underworld
 */
UCLASS()
class RAJASTHANCORE_API URajasthanMainMenuWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanMainMenuWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	// Menu Action Handlers
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnNewGameClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnContinueClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnStoryModeClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnSettingsClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnGarageClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnExtrasClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnCreditsClicked();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|MainMenu")
	void OnExitGameClicked();

	UFUNCTION(BlueprintPure, Category = "Rajasthan|UI|MainMenu")
	bool HasExistingSaveGame() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rajasthan|UI|MainMenu")
	FName StartingLevelName = FName("L_TharDesert_OpenWorld");

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|MainMenu")
	bool bSaveGameAvailable = false;
};
