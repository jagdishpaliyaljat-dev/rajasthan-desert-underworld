// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanSmartphoneWidget.h"
#include "UI/RajasthanUIManagerSubsystem.h"
#include "Economy/RajasthanEconomySubsystem.h"
#include "Game/RajasthanGameInstance.h"

URajasthanSmartphoneWidget::URajasthanSmartphoneWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bPausesGameWhileActive = false;
	bRequiresCursor = true;

	auto AddContact = [this](FName ID, const TCHAR* Name, const TCHAR* Role, const TCHAR* Phone) {
		FRajasthanPhoneContact C;
		C.ContactID = ID;
		C.ContactName = FText::FromString(Name);
		C.ContactRole = FText::FromString(Role);
		C.PhoneNumber = Phone;
		ContactsList.Add(C);
	};

	AddContact(FName("Vikram"), TEXT("Vikram Singhania"), TEXT("Cartel Kingpin"), TEXT("+91 98290 11001"));
	AddContact(FName("Saleem"), TEXT("Ustad Saleem Mechanic"), TEXT("Chop Shop & Tuner"), TEXT("+91 98290 22002"));
	AddContact(FName("Jagat"), TEXT("Jagat Hawala"), TEXT("Underground Money Broker"), TEXT("+91 98290 33003"));
	AddContact(FName("InspectorRathore"), TEXT("Inspector Rathore"), TEXT("Corrupt Police Contact"), TEXT("+91 98290 44004"));
}

void URajasthanSmartphoneWidget::NativeConstruct()
{
	Super::NativeConstruct();
	ActiveApp = ERajasthanPhoneApp::Home;
}

void URajasthanSmartphoneWidget::OpenApp(ERajasthanPhoneApp App)
{
	ActiveApp = App;
	PlayUISound(ERajasthanUISoundType::TabSwitch);
	TriggerHapticFeedback(1);
}

void URajasthanSmartphoneWidget::ReturnToHome()
{
	ActiveApp = ERajasthanPhoneApp::Home;
	PlayUISound(ERajasthanUISoundType::MenuClose);
	TriggerHapticFeedback(1);
}

void URajasthanSmartphoneWidget::DialContact(FName ContactID)
{
	PlayUISound(ERajasthanUISoundType::ButtonClick);
	TriggerHapticFeedback(2);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->ShowNotification(FText::FromString(TEXT("CALL CONNECTED")), 
				FText::FromString(TEXT("Secure scrambler activated for underworld communications.")), 0, 3.0f);
		}
	}
}

void URajasthanSmartphoneWidget::SendHawalaTransfer(int64 Amount, const FString& RecipientName)
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanEconomySubsystem* Econ = GI->GetSubsystem<URajasthanEconomySubsystem>())
		{
			if (Econ->DeductCash(Amount))
			{
				PlayUISound(ERajasthanUISoundType::SuccessTone);
				TriggerHapticFeedback(2);
				if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
				{
					UIMgr->ShowNotification(FText::FromString(TEXT("HAWALA TRANSFER COMPLETE")), 
						FText::Format(FText::FromString(TEXT("Transferred ₹{0} securely to {1}.")), FText::AsNumber(Amount), FText::FromString(RecipientName)), 1, 4.0f);
				}
				return;
			}
		}

		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			PlayUISound(ERajasthanUISoundType::WarningAlert);
			UIMgr->ShowNotification(FText::FromString(TEXT("TRANSFER REJECTED")), 
				FText::FromString(TEXT("Insufficient hawala cash balance in account.")), 2, 3.0f);
		}
	}
}

void URajasthanSmartphoneWidget::ClosePhone()
{
	PlayUISound(ERajasthanUISoundType::MenuClose);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (URajasthanUIManagerSubsystem* UIMgr = GI->GetSubsystem<URajasthanUIManagerSubsystem>())
		{
			UIMgr->SetUIMode(ERajasthanUIMode::GameplayHUD);
		}
	}
}
