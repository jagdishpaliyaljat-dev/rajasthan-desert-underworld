// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "GameplayTagContainer.h"
#include "RajasthanSaveGame.generated.h"

USTRUCT(BlueprintType)
struct FRajasthanSavedItem
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	FName ItemID;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	int32 Quantity = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	int32 SlotIndex = 0;
};

USTRUCT(BlueprintType)
struct FRajasthanSavedMission
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	FName MissionID;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	int32 CurrentStage = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	bool bIsCompleted = false;
};

/**
 * SaveGame object for Rajasthan: The Desert Underworld
 */
UCLASS()
class RAJASTHANCORE_API URajasthanSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	URajasthanSaveGame();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveMetadata")
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveMetadata")
	FDateTime Timestamp;

	// Player Stats
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "PlayerState")
	FTransform PlayerTransform;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "PlayerState")
	float PlayerHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "PlayerState")
	float PlayerArmor;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "PlayerState")
	int64 PlayerCash;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "PlayerState")
	int32 WantedLevel;

	// Subsystem Saved States
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Inventory")
	TArray<FRajasthanSavedItem> SavedInventory;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Missions")
	TArray<FRajasthanSavedMission> SavedMissions;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "World")
	float TimeOfDay;
};
