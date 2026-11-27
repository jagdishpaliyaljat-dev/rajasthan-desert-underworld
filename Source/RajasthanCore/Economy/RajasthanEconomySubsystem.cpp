// Copyright Epic Games, Inc. All Rights Reserved.

#include "Economy/RajasthanEconomySubsystem.h"

URajasthanEconomySubsystem::URajasthanEconomySubsystem()
	: CurrentCash(10000) // Starting street money in INR
{
}

void URajasthanEconomySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTemp, Log, TEXT("RajasthanEconomySubsystem online. Starting balance: Rs. %lld"), CurrentCash);
}

void URajasthanEconomySubsystem::AddCash(int64 Amount)
{
	if (Amount <= 0)
	{
		return;
	}

	CurrentCash += Amount;
	OnCashChanged.Broadcast(CurrentCash, Amount);
	UE_LOG(LogTemp, Log, TEXT("Added Rs. %lld. New balance: Rs. %lld"), Amount, CurrentCash);
}

bool URajasthanEconomySubsystem::DeductCash(int64 Amount)
{
	if (Amount <= 0 || CurrentCash < Amount)
	{
		UE_LOG(LogTemp, Warning, TEXT("Transaction rejected: Insufficient funds (Current: %lld, Required: %lld)"), CurrentCash, Amount);
		return false;
	}

	CurrentCash -= Amount;
	OnCashChanged.Broadcast(CurrentCash, -Amount);
	UE_LOG(LogTemp, Log, TEXT("Deducted Rs. %lld. Remaining balance: Rs. %lld"), Amount, CurrentCash);
	return true;
}
