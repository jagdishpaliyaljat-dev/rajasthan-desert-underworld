// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanHUD.h"
#include "Engine/Canvas.h"

ARajasthanHUD::ARajasthanHUD()
	: bShowDebugCrosshair(true)
	, bShowPerformanceStats(false)
{
}

void ARajasthanHUD::DrawHUD()
{
	Super::DrawHUD();

	if (bShowDebugCrosshair && Canvas)
	{
		const FVector2D Center(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.5f);
		DrawRect(FLinearColor::White, Center.X - 2.0f, Center.Y - 2.0f, 4.0f, 4.0f);
	}
}
