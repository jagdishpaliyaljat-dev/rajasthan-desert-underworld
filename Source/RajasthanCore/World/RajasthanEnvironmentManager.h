// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Game/RajasthanGameState.h"
#include "RajasthanEnvironmentManager.generated.h"

class ADirectionalLight;
class ASkyAtmosphere;
class AExponentialHeightFog;

/**
 * Environment Controller managing 24-Hour Day/Night Sunlight, Street Lighting, and Desert Atmosphere
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanEnvironmentManager : public AActor
{
	GENERATED_BODY()

public:
	ARajasthanEnvironmentManager();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Updates celestial lighting and street illumination from GameState time */
	UFUNCTION(BlueprintCallable, Category = "Environment|Time")
	void UpdateSunAndLighting(float TimeOfDayHours);

	/** Sets dust storm atmospheric intensity */
	UFUNCTION(BlueprintCallable, Category = "Environment|Weather")
	void SetDustStormIntensity(float Intensity); // 0.0 = Clear, 1.0 = Dense Thar Dust Storm

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Environment|Lighting")
	TObjectPtr<ADirectionalLight> SunDirectionalLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Environment|Lighting")
	TObjectPtr<ASkyAtmosphere> SkyAtmosphereActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Environment|Lighting")
	TObjectPtr<AExponentialHeightFog> DesertAtmosphericFog;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Environment|State")
	bool bStreetLightsActive;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Environment|State")
	float CurrentDustIntensity;

protected:
	void UpdateStreetLightNetwork(bool bTurnOn);
};
