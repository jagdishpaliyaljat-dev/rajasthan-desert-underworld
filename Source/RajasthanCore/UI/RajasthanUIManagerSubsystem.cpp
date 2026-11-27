// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanUIManagerSubsystem.h"

URajasthanUIManagerSubsystem::URajasthanUIManagerSubsystem()
	: CurrentUIMode(ERajasthanUIMode::GameplayHUD)
{
}

void URajasthanUIManagerSubsystem::SetUIMode(ERajasthanUIMode NewMode)
{
	if (CurrentUIMode != NewMode)
	{
		CurrentUIMode = NewMode;
		OnUIModeChanged.Broadcast(CurrentUIMode);
		UE_LOG(LogTemp, Log, TEXT("UI Mode switched to %d"), static_cast<uint8>(NewMode));
	}
}

void URajasthanUIManagerSubsystem::ShowMissionNotification(FText Title, FText Message)
{
	UE_LOG(LogTemp, Log, TEXT("UI Notification: [%s] %s"), *Title.ToString(), *Message.ToString());
}
