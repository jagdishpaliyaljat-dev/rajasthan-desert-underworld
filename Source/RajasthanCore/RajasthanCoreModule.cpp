// Copyright Epic Games, Inc. All Rights Reserved.

#include "RajasthanCoreModule.h"
#include "Modules/ModuleManager.h"

#define LOCTEXT_NAMESPACE "FRajasthanCoreModule"

void FRajasthanCoreModule::StartupModule()
{
	// Initialization code for Rajasthan Core Module
	UE_LOG(LogTemp, Log, TEXT("RajasthanCore: Module Started Successfully."));
}

void FRajasthanCoreModule::ShutdownModule()
{
	// Cleanup code for Rajasthan Core Module
	UE_LOG(LogTemp, Log, TEXT("RajasthanCore: Module Shut Down."));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_PRIMARY_GAME_MODULE(FRajasthanCoreModule, RajasthanCore, "RajasthanCore");
