// Copyright Epic Games, Inc. All Rights Reserved.

#include "Inventory/RajasthanInventoryComponent.h"

URajasthanInventoryComponent::URajasthanInventoryComponent()
	: MaxSlots(20)
	, MaxCarryingWeight(50.0f)
{
	PrimaryComponentTick.bCanEverTick = false;
	Slots.SetNum(MaxSlots);
}

bool URajasthanInventoryComponent::AddItem(URajasthanItemDataAsset* Item, int32 Quantity)
{
	if (!Item || Quantity <= 0)
	{
		return false;
	}

	const float AdditionalWeight = Item->Weight * Quantity;
	if (GetCurrentWeight() + AdditionalWeight > MaxCarryingWeight)
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot add item %s: Over encumbered!"), *Item->DisplayName.ToString());
		return false;
	}

	// First pass: stack onto existing slot if stackable
	if (Item->MaxStackSize > 1)
	{
		for (FRajasthanInventorySlot& Slot : Slots)
		{
			if (Slot.ItemData == Item && Slot.Quantity < Item->MaxStackSize)
			{
				const int32 CanAdd = FMath::Min(Quantity, Item->MaxStackSize - Slot.Quantity);
				Slot.Quantity += CanAdd;
				Quantity -= CanAdd;

				if (Quantity <= 0)
				{
					OnInventoryUpdated.Broadcast(Slots);
					return true;
				}
			}
		}
	}

	// Second pass: place in first empty slot
	for (FRajasthanInventorySlot& Slot : Slots)
	{
		if (Slot.ItemData == nullptr)
		{
			Slot.ItemData = Item;
			Slot.Quantity = Quantity;
			OnInventoryUpdated.Broadcast(Slots);
			return true;
		}
	}

	return false;
}

bool URajasthanInventoryComponent::RemoveItem(FName ItemID, int32 Quantity)
{
	if (ItemID == NAME_None || Quantity <= 0)
	{
		return false;
	}

	for (FRajasthanInventorySlot& Slot : Slots)
	{
		if (Slot.ItemData && Slot.ItemData->ItemID == ItemID)
		{
			if (Slot.Quantity <= Quantity)
			{
				Quantity -= Slot.Quantity;
				Slot.ItemData = nullptr;
				Slot.Quantity = 0;
			}
			else
			{
				Slot.Quantity -= Quantity;
				Quantity = 0;
			}

			if (Quantity <= 0)
			{
				OnInventoryUpdated.Broadcast(Slots);
				return true;
			}
		}
	}

	OnInventoryUpdated.Broadcast(Slots);
	return false;
}

float URajasthanInventoryComponent::GetCurrentWeight() const
{
	float TotalWeight = 0.0f;
	for (const FRajasthanInventorySlot& Slot : Slots)
	{
		if (Slot.ItemData)
		{
			TotalWeight += Slot.ItemData->Weight * Slot.Quantity;
		}
	}
	return TotalWeight;
}
