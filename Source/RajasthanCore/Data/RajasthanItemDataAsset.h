// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "RajasthanItemDataAsset.generated.h"

UENUM(BlueprintType)
enum class ERajasthanItemType : uint8
{
	Weapon UMETA(DisplayName = "Weapon"),
	Ammo UMETA(DisplayName = "Ammunition"),
	Contraband UMETA(DisplayName = "Contraband / Black Market"),
	Consumable UMETA(DisplayName = "Consumable / Health"),
	QuestItem UMETA(DisplayName = "Mission Critical Item"),
	VehicleKey UMETA(DisplayName = "Vehicle Key")
};

/**
 * Primary Data Asset for items in Rajasthan: The Desert Underworld
 */
UCLASS(BlueprintType)
class RAJASTHANCORE_API URajasthanItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URajasthanItemDataAsset();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Details")
	FName ItemID;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Details")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Details")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Details")
	ERajasthanItemType ItemType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Details")
	FGameplayTag ItemCategoryTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory & Economy")
	int32 BasePrice;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory & Economy")
	float Weight;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory & Economy")
	int32 MaxStackSize;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuals")
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuals")
	TSoftObjectPtr<UStaticMesh> WorldMesh;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId(TEXT("RajasthanItem"), ItemID);
	}
};
