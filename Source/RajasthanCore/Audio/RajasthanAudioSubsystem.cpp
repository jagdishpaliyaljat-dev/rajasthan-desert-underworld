// Copyright Epic Games, Inc. All Rights Reserved.

#include "Audio/RajasthanAudioSubsystem.h"

URajasthanAudioSubsystem::URajasthanAudioSubsystem()
	: CurrentRadioStation(ERajasthanRadioStation::DesertFolkWave)
{
}

void URajasthanAudioSubsystem::TuneToStation(ERajasthanRadioStation NewStation)
{
	if (CurrentRadioStation != NewStation)
	{
		CurrentRadioStation = NewStation;
		OnRadioStationChanged.Broadcast(CurrentRadioStation);
		UE_LOG(LogTemp, Log, TEXT("Vehicle radio tuned to station index: %d"), static_cast<uint8>(CurrentRadioStation));
	}
}

void URajasthanAudioSubsystem::NextStation()
{
	uint8 NextIndex = static_cast<uint8>(CurrentRadioStation) + 1;
	if (NextIndex > static_cast<uint8>(ERajasthanRadioStation::PoliceScanner))
	{
		NextIndex = 0; // Wrap around to Off
	}
	TuneToStation(static_cast<ERajasthanRadioStation>(NextIndex));
}
