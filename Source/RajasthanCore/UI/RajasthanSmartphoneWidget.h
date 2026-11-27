// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/RajasthanUserWidget.h"
#include "RajasthanSmartphoneWidget.generated.h"

UENUM(BlueprintType)
enum class ERajasthanPhoneApp : uint8
{
	Home UMETA(DisplayName = "Home Screen"),
	Contacts UMETA(DisplayName = "Underworld Contacts"),
	Messages UMETA(DisplayName = "Encrypted Messages"),
	Calls UMETA(DisplayName = "Phone Dialer / Active Call"),
	GPSMap UMETA(DisplayName = "GPS Navigation"),
	Camera UMETA(DisplayName = "Surveillance Camera"),
	HawalaBanking UMETA(DisplayName = "Hawala Cash Transfer"),
	Missions UMETA(DisplayName = "Cartel Contracts")
};

USTRUCT(BlueprintType)
struct FRajasthanPhoneContact
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Smartphone")
	FName ContactID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Smartphone")
	FText ContactName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Smartphone")
	FText ContactRole;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Smartphone")
	FString PhoneNumber;
};

/**
 * AAA In-Game Smartphone UI ("Marwar OS") for protagonist
 */
UCLASS()
class RAJASTHANCORE_API URajasthanSmartphoneWidget : public URajasthanUserWidget
{
	GENERATED_BODY()

public:
	URajasthanSmartphoneWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Smartphone")
	void OpenApp(ERajasthanPhoneApp App);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Smartphone")
	void ReturnToHome();

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Smartphone")
	void DialContact(FName ContactID);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Smartphone")
	void SendHawalaTransfer(int64 Amount, const FString& RecipientName);

	UFUNCTION(BlueprintCallable, Category = "Rajasthan|UI|Smartphone")
	void ClosePhone();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Smartphone")
	ERajasthanPhoneApp ActiveApp = ERajasthanPhoneApp::Home;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Smartphone")
	TArray<FRajasthanPhoneContact> ContactsList;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Smartphone")
	FString CurrentTimeString = TEXT("12:45");

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rajasthan|UI|Smartphone")
	int32 BatteryPercent = 88;
};
