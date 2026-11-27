// Copyright Epic Games, Inc. All Rights Reserved.

#include "Game/RajasthanGameMode.h"
#include "Game/RajasthanGameState.h"
#include "Player/RajasthanCharacter.h"
#include "Player/RajasthanPlayerController.h"
#include "UI/RajasthanHUD.h"

ARajasthanGameMode::ARajasthanGameMode()
{
	DefaultPawnClass = ARajasthanCharacter::StaticClass();
	PlayerControllerClass = ARajasthanPlayerController::StaticClass();
	GameStateClass = ARajasthanGameState::StaticClass();
	HUDClass = ARajasthanHUD::StaticClass();
}

void ARajasthanGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	UE_LOG(LogTemp, Log, TEXT("RajasthanGameMode: Initializing map %s for open-world simulation."), *MapName);
}

void ARajasthanGameMode::RestartPlayer(AController* NewPlayer)
{
	Super::RestartPlayer(NewPlayer);
}

void ARajasthanGameMode::RespawnAtNearestSafehouse(AController* Controller)
{
	if (Controller)
	{
		RestartPlayer(Controller);
	}
}
