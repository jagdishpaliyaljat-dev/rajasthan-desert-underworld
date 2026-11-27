// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Save/RajasthanSaveGame.h"
#include "Settings/RajasthanGameUserSettings.h"
#include "RajasthanGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSaveGameCompleted, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLoadGameCompleted, URajasthanSaveGame*, LoadedData);

/**
 * Root GameInstance for Rajasthan: The Desert Underworld
 */
UCLASS()
class RAJASTHANCORE_API URajasthanGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	URajasthanGameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;

	/** Async Save System */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void SaveGameAsync(const FString& SlotName = TEXT("AutoSave"));

	/** Async Load System */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void LoadGameAsync(const FString& SlotName = TEXT("AutoSave"));

	UFUNCTION(BlueprintPure, Category = "SaveSystem")
	URajasthanSaveGame* GetCurrentSaveData() const { return CurrentSaveData; }

	UPROPERTY(BlueprintAssignable, Category = "SaveSystem|Events")
	FOnSaveGameCompleted OnSaveCompleted;

	UPROPERTY(BlueprintAssignable, Category = "SaveSystem|Events")
	FOnLoadGameCompleted OnLoadCompleted;

protected:
	UPROPERTY(Transient)
	TObjectPtr<URajasthanSaveGame> CurrentSaveData;

	void DetectAndApplyPlatformProfiles();
};
