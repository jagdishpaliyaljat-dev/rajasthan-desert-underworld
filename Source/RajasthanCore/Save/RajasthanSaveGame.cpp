// Copyright Epic Games, Inc. All Rights Reserved.

#include "Save/RajasthanSaveGame.h"

URajasthanSaveGame::URajasthanSaveGame()
	: SaveSlotName(TEXT("ManualSave_01"))
	, Timestamp(FDateTime::Now())
	, PlayerHealth(100.0f)
	, PlayerArmor(0.0f)
	, PlayerCash(5000)
	, WantedLevel(0)
	, TimeOfDay(12.0f)
{
}
