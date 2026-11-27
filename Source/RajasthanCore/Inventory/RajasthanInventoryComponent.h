// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/RajasthanItemDataAsset.h"
#include "RajasthanInventoryComponent.generated.h"

USTRUCT(BlueprintType)
struct FRajasthanInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TObjectPtr<URajasthanItemDataAsset> ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 Quantity = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryUpdated, const TArray<FRajasthanInventorySlot>&, UpdatedSlots);

/**
 * Modular Inventory Component for Players and Storage
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanInventoryComponent();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory")
	int32 MaxSlots;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory")
	float MaxCarryingWeight;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(URajasthanItemDataAsset* Item, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(FName ItemID, int32 Quantity = 1);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	float GetCurrentWeight() const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	const TArray<FRajasthanInventorySlot>& GetSlots() const { return Slots; }

	UPROPERTY(BlueprintAssignable, Category = "Inventory|Events")
	FOnInventoryUpdated OnInventoryUpdated;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FRajasthanInventorySlot> Slots;
};
