// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/PlayerCustomizationComponent.h"
#include "RajasthanCustomizationWidget.generated.h"

class APlayerCharacter;

/**
 * Character Wardrobe and Traditional Rajasthani Outfit Customizer UI
 */
UCLASS()
class RAJASTHANCORE_API URajasthanCustomizationWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URajasthanCustomizationWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	/** Selects specific traditional outfit */
	UFUNCTION(BlueprintCallable, Category = "Customization")
	void SelectOutfit(ERajasthanOutfitCategory Category);

	/** Selects traditional Jodhpuri Safa / Pagri */
	UFUNCTION(BlueprintCallable, Category = "Customization")
	void SelectTurban(int32 TurbanIndex);

	/** Selects primary outfit color tint */
	UFUNCTION(BlueprintCallable, Category = "Customization")
	void SelectColor(FLinearColor Color);

protected:
	UPROPERTY(Transient)
	TObjectPtr<APlayerCharacter> PlayerCharacter;
};
