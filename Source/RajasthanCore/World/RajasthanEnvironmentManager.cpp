// Copyright Epic Games, Inc. All Rights Reserved.

#include "World/RajasthanEnvironmentManager.h"
#include "Engine/DirectionalLight.h"
#include "Components/LightComponent.h"
#include "Game/RajasthanGameState.h"
#include "Kismet/GameplayStatics.h"

ARajasthanEnvironmentManager::ARajasthanEnvironmentManager()
	: SunDirectionalLight(nullptr)
	, SkyAtmosphereActor(nullptr)
	, DesertAtmosphericFog(nullptr)
	, bStreetLightsActive(false)
	, CurrentDustIntensity(0.0f)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.5f; // Low-frequency tick for mobile optimization
}

void ARajasthanEnvironmentManager::BeginPlay()
{
	Super::BeginPlay();
	UpdateSunAndLighting(12.0f); // Default to midday
}

void ARajasthanEnvironmentManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (ARajasthanGameState* GS = Cast<ARajasthanGameState>(UGameplayStatics::GetGameState(this)))
	{
		UpdateSunAndLighting(GS->TimeOfDayHours);
	}
}

void ARajasthanEnvironmentManager::UpdateSunAndLighting(float TimeOfDayHours)
{
	// Calculate Sun Pitch: 0h = -90 (midnight), 6h = 0 (sunrise), 12h = 90 (noon), 18h = 0 (sunset)
	const float SunPitch = ((TimeOfDayHours - 6.0f) / 12.0f) * 180.0f;
	const FRotator SunRotation(SunPitch, -45.0f, 0.0f);

	if (SunDirectionalLight)
	{
		SunDirectionalLight->SetActorRotation(SunRotation);

		// Dim sun intensity when below horizon
		if (SunPitch < 0.0f || SunPitch > 180.0f)
		{
			SunDirectionalLight->GetLightComponent()->SetIntensity(0.1f); // Moonlight
		}
		else
		{
			// Golden hour warmth at sunrise / sunset
			const float NormalizedDay = FMath::Sin(FMath::DegreesToRadians(SunPitch));
			SunDirectionalLight->GetLightComponent()->SetIntensity(FMath::Lerp(1.5f, 8.0f, NormalizedDay));
		}
	}

	// Night hours in Jaipur: 18:30 to 05:30
	const bool bShouldLightsBeOn = (TimeOfDayHours >= 18.5f || TimeOfDayHours <= 5.5f);
	if (bStreetLightsActive != bShouldLightsBeOn)
	{
		UpdateStreetLightNetwork(bShouldLightsBeOn);
	}
}

void ARajasthanEnvironmentManager::UpdateStreetLightNetwork(bool bTurnOn)
{
	bStreetLightsActive = bTurnOn;
	UE_LOG(LogTemp, Log, TEXT("Jaipur street and bazaar lighting switched %s."), bTurnOn ? TEXT("ON") : TEXT("OFF"));
}

void ARajasthanEnvironmentManager::SetDustStormIntensity(float Intensity)
{
	CurrentDustIntensity = FMath::Clamp(Intensity, 0.0f, 1.0f);
	UE_LOG(LogTemp, Log, TEXT("Thar desert dust atmospheric intensity: %.2f"), CurrentDustIntensity);
}
