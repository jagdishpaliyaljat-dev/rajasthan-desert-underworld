// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RajasthanHUD.generated.h"

/**
 * Base HUD class for canvas debug drawing, crosshair, and UI container
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanHUD : public AHUD
{
	GENERATED_BODY()

public:
	ARajasthanHUD();

	virtual void DrawHUD() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	bool bShowDebugCrosshair;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	bool bShowPerformanceStats;
};
