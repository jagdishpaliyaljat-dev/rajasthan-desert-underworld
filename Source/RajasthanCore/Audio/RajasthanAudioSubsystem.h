// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RajasthanAudioSubsystem.generated.h"

UENUM(BlueprintType)
enum class ERajasthanRadioStation : uint8
{
	Off UMETA(DisplayName = "Radio Off"),
	DesertFolkWave UMETA(DisplayName = "98.4 Thar Folk & Sarangi Beats"),
	MarwarUnderworldRap UMETA(DisplayName = "102.1 Desi Hip Hop & Cartel Bass"),
	JaipurRetroClassics UMETA(DisplayName = "106.8 Golden Era Bollywood"),
	PoliceScanner UMETA(DisplayName = "State Police Dispatch Frequency")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRadioStationChanged, ERajasthanRadioStation, NewStation);

/**
 * GameInstance Subsystem managing vehicular radio stations and ambient dynamic desert soundscapes
 */
UCLASS()
class RAJASTHANCORE_API URajasthanAudioSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	URajasthanAudioSubsystem();

	UFUNCTION(BlueprintCallable, Category = "Audio|Radio")
	void TuneToStation(ERajasthanRadioStation NewStation);

	UFUNCTION(BlueprintCallable, Category = "Audio|Radio")
	void NextStation();

	UFUNCTION(BlueprintPure, Category = "Audio|Radio")
	ERajasthanRadioStation GetCurrentStation() const { return CurrentRadioStation; }

	UPROPERTY(BlueprintAssignable, Category = "Audio|Events")
	FOnRadioStationChanged OnRadioStationChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio")
	ERajasthanRadioStation CurrentRadioStation;
};
