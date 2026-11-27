// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RajasthanGameMode.generated.h"

/**
 * Open World GameMode for Rajasthan: The Desert Underworld
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ARajasthanGameMode();

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void RestartPlayer(AController* NewPlayer) override;

	/** Spawns player at designated safehouse or hospital after bust/death */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|Respawn")
	void RespawnAtNearestSafehouse(AController* Controller);
};
