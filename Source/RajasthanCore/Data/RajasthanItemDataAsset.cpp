// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RajasthanItemDataAsset.h"

URajasthanItemDataAsset::URajasthanItemDataAsset()
	: ItemID(NAME_None)
	, ItemType(ERajasthanItemType::Contraband)
	, BasePrice(100)
	, Weight(1.0f)
	, MaxStackSize(1)
{
}
