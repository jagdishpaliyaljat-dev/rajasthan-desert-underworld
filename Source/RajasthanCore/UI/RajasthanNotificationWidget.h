// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanNotificationWidget.generated.h"

UENUM(BlueprintType)
enum class ERajasthanNotificationSeverity : uint8
{
	Info UMETA(DisplayName = "General Information"),
	Success UMETA(DisplayName = "Success / Cash Gained"),
	Warning UMETA(DisplayName = "Warning Alert"),
	Danger UMETA(DisplayName = "Police / Underworld Threat"),
	MissionObjective UMETA(DisplayName = "Mission Objective Updated")
};

/**
 * Animated dynamic in-game notification banner
 */
UCLASS()
class RAJASTHANCORE_API URajasthanNotificationWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Notification")
	void ShowNotification(const FText& InTitle, const FText& InMessage, ERajasthanNotificationSeverity InSeverity, float DurationSeconds = 4.0f);

	UFUNCTION(BlueprintImplementableEvent, Category = "Rajasthan|UI|Notification")
	void OnNotificationDisplayed(const FText& Title, const FText& Message, ERajasthanNotificationSeverity Severity);

	UFUNCTION(BlueprintImplementableEvent, Category = "Rajasthan|UI|Notification")
	void OnNotificationDismissed();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Notification")
	FText TitleText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Notification")
	FText MessageText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Notification")
	ERajasthanNotificationSeverity SeverityLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Notification")
	float RemainingDisplayTime;

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
