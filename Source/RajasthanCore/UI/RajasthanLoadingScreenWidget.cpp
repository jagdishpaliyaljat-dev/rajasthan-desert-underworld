// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanLoadingScreenWidget.h"

URajasthanLoadingScreenWidget::URajasthanLoadingScreenWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, CurrentProgress(0.0f)
{
	bRequiresCursor = false;
	bPausesGameWhileActive = false;

	LoreTips.Add(FText::FromString(TEXT("Tip: Evade Rajasthan Police search radii by escaping into the Thar sand dunes.")));
	LoreTips.Add(FText::FromString(TEXT("Tip: Visit local mechanic garages in Jodhpur to armor your vehicle before cartel heists.")));
	LoreTips.Add(FText::FromString(TEXT("Tip: Keep an eye on your vehicle's fuel gauge during high-speed desert highway runs.")));
	LoreTips.Add(FText::FromString(TEXT("Tip: Cash earned through underground smuggling can be deposited securely via your in-game smartphone.")));
	LoreTips.Add(FText::FromString(TEXT("Tip: Thar dust storms drastically reduce visibility; switch on high beams.")));

	BackgroundSceneNames.Add(TEXT("Mehrangarh Fort Midnight Citadel"));
	BackgroundSceneNames.Add(TEXT("Jaisalmer Golden Sand Dunes"));
	BackgroundSceneNames.Add(TEXT("Jaipur Pink City Neon Bazaar"));
	BackgroundSceneNames.Add(TEXT("Pushkar Desert Highway Oasis"));
}

void URajasthanLoadingScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();
	ActiveLoreTip = GetRandomLoreTip();
	SetLoadingProgress(0.0f);
}

void URajasthanLoadingScreenWidget::SetLoadingProgress(float InProgress)
{
	CurrentProgress = FMath::Clamp(InProgress, 0.0f, 1.0f);
	OnProgressUpdated(CurrentProgress);
}

FText URajasthanLoadingScreenWidget::GetRandomLoreTip() const
{
	if (LoreTips.Num() > 0)
	{
		int32 Index = FMath::RandRange(0, LoreTips.Num() - 1);
		return LoreTips[Index];
	}
	return FText::FromString(TEXT("Survive the desert underworld."));
}
