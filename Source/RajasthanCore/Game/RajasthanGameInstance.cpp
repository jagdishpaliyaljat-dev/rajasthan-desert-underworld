// Copyright Epic Games, Inc. All Rights Reserved.

#include "Game/RajasthanGameInstance.h"
#include "Data/RajasthanGameplayTags.h"
#include "Kismet/GameplayStatics.h"

URajasthanGameInstance::URajasthanGameInstance()
	: CurrentSaveData(nullptr)
{
}

void URajasthanGameInstance::Init()
{
	Super::Init();

	// Initialize Gameplay Tags
	FRajasthanGameplayTags::InitializeNativeTags();

	// Detect device capabilities and configure graphics profile
	DetectAndApplyPlatformProfiles();

	UE_LOG(LogTemp, Log, TEXT("RajasthanGameInstance initialized successfully."));
}

void URajasthanGameInstance::Shutdown()
{
	UE_LOG(LogTemp, Log, TEXT("RajasthanGameInstance shutting down."));
	Super::Shutdown();
}

void URajasthanGameInstance::DetectAndApplyPlatformProfiles()
{
	URajasthanGameUserSettings* Settings = URajasthanGameUserSettings::GetRajasthanGameUserSettings();
	if (!Settings)
	{
		return;
	}

#if PLATFORM_ANDROID
	// Mobile-first default initialization
	Settings->ApplyDevicePreset(ERajasthanDeviceTier::Android_Mid);
	UE_LOG(LogTemp, Log, TEXT("Rajasthan: Detected Android Platform. Applied Android_Mid profile."));
#elif PLATFORM_WINDOWS
	// PC default initialization
	Settings->ApplyDevicePreset(ERajasthanDeviceTier::PC_High);
	UE_LOG(LogTemp, Log, TEXT("Rajasthan: Detected Windows Platform. Applied PC_High profile."));
#else
	Settings->ApplyDevicePreset(ERajasthanDeviceTier::Android_Mid);
#endif
}

void URajasthanGameInstance::SaveGameAsync(const FString& SlotName)
{
	if (!CurrentSaveData)
	{
		CurrentSaveData = Cast<URajasthanSaveGame>(UGameplayStatics::CreateSaveGameObject(URajasthanSaveGame::StaticClass()));
	}

	CurrentSaveData->SaveSlotName = SlotName;
	CurrentSaveData->Timestamp = FDateTime::Now();

	// Async save to prevent frame drops in open-world streaming
	UGameplayStatics::AsyncSaveGameToSlot(
		CurrentSaveData,
		SlotName,
		0,
		FAsyncSaveGameToSlotDelegate::CreateLambda([this](const FString& InSlotName, const int32 InUserIndex, bool bSuccess)
		{
			UE_LOG(LogTemp, Log, TEXT("Async save to slot %s completed with status: %s"), *InSlotName, bSuccess ? TEXT("SUCCESS") : TEXT("FAILED"));
			OnSaveCompleted.Broadcast(bSuccess);
		})
	);
}

void URajasthanGameInstance::LoadGameAsync(const FString& SlotName)
{
	UGameplayStatics::AsyncLoadGameFromSlot(
		SlotName,
		0,
		FAsyncLoadGameFromSlotDelegate::CreateLambda([this](const FString& InSlotName, const int32 InUserIndex, USaveGame* LoadedGame)
		{
			CurrentSaveData = Cast<URajasthanSaveGame>(LoadedGame);
			const bool bSuccess = (CurrentSaveData != nullptr);
			UE_LOG(LogTemp, Log, TEXT("Async load from slot %s completed with status: %s"), *InSlotName, bSuccess ? TEXT("SUCCESS") : TEXT("FAILED"));
			OnLoadCompleted.Broadcast(CurrentSaveData);
		})
	);
}
