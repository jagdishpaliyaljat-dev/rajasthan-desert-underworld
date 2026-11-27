// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanNotificationWidget.h"

void URajasthanNotificationWidget::ShowNotification(const FText& InTitle, const FText& InMessage, ERajasthanNotificationSeverity InSeverity, float DurationSeconds)
{
	TitleText = InTitle;
	MessageText = InMessage;
	SeverityLevel = InSeverity;
	RemainingDisplayTime = FMath::Max(1.0f, DurationSeconds);

	if (InSeverity == ERajasthanNotificationSeverity::Danger)
	{
		PlayUISound(ERajasthanUISoundType::WantedStarAlert);
		TriggerHapticFeedback(3);
	}
	else if (InSeverity == ERajasthanNotificationSeverity::Success)
	{
		PlayUISound(ERajasthanUISoundType::SuccessTone);
		TriggerHapticFeedback(1);
	}
	else
	{
		PlayUISound(ERajasthanUISoundType::TabSwitch);
	}

	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	OnNotificationDisplayed(TitleText, MessageText, SeverityLevel);
}

void URajasthanNotificationWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (RemainingDisplayTime > 0.0f)
	{
		RemainingDisplayTime -= InDeltaTime;
		if (RemainingDisplayTime <= 0.0f)
		{
			RemainingDisplayTime = 0.0f;
			OnNotificationDismissed();
			SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}
