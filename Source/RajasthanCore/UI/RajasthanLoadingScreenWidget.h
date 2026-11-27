// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanLoadingScreenWidget.generated.h"

/**
 * Cinematic Loading Screen with live streaming progress and cultural lore tips
 */
UCLASS()
class RAJASTHANCORE_API URajasthanLoadingScreenWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanLoadingScreenWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	/** Sets genuine level streaming / asset preloading progress (0.0 to 1.0) */
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Loading")
	void SetLoadingProgress(float InProgress);

	/** Returns a random contextual lore tip */
	UFUNCTION(BlueprintPure, Category = "Rajasthan|UI|Loading")
	FText GetRandomLoreTip() const;

	UFUNCTION(BlueprintImplementableEvent, Category = "Rajasthan|UI|Loading")
	void OnProgressUpdated(float ProgressNormalized);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Loading")
	float CurrentProgress;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Loading")
	FText ActiveLoreTip;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rajasthan|UI|Loading")
	TArray<FText> LoreTips;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rajasthan|UI|Loading")
	TArray<FString> BackgroundSceneNames;
};
