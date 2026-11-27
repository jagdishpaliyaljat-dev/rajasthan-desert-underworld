// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RajasthanCustomizationWidget.h"
#include "Player/PlayerCharacter.h"
#include "Player/PlayerCustomizationComponent.h"
#include "Kismet/GameplayStatics.h"

URajasthanCustomizationWidget::URajasthanCustomizationWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, PlayerCharacter(nullptr)
{
}

void URajasthanCustomizationWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
}

void URajasthanCustomizationWidget::SelectOutfit(ERajasthanOutfitCategory Category)
{
	if (PlayerCharacter && PlayerCharacter->CustomizationComp)
	{
		FRajasthanCharacterAppearance Appearance = PlayerCharacter->CustomizationComp->GetCurrentAppearance();
		Appearance.OutfitCategory = Category;
		PlayerCharacter->CustomizationComp->ApplyAppearance(Appearance);
	}
}

void URajasthanCustomizationWidget::SelectTurban(int32 TurbanIndex)
{
	if (PlayerCharacter && PlayerCharacter->CustomizationComp)
	{
		FRajasthanCharacterAppearance Appearance = PlayerCharacter->CustomizationComp->GetCurrentAppearance();
		Appearance.TurbanIndex = TurbanIndex;
		PlayerCharacter->CustomizationComp->ApplyAppearance(Appearance);
	}
}

void URajasthanCustomizationWidget::SelectColor(FLinearColor Color)
{
	if (PlayerCharacter && PlayerCharacter->CustomizationComp)
	{
		FRajasthanCharacterAppearance Appearance = PlayerCharacter->CustomizationComp->GetCurrentAppearance();
		Appearance.PrimaryColor = Color;
		PlayerCharacter->CustomizationComp->ApplyAppearance(Appearance);
	}
}
