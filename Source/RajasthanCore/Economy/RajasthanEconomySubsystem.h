// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RajasthanEconomySubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCashBalanceChanged, int64, NewBalance, int64, Delta);

/**
 * GameInstance Subsystem managing player cash, black market hawala, and transaction security
 * Uses strict 64-bit integer arithmetic to prevent IEEE-754 floating point rounding errors.
 */
UCLASS()
class RAJASTHANCORE_API URajasthanEconomySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	URajasthanEconomySubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Adds funds to player wallet (rupees) */
	UFUNCTION(BlueprintCallable, Category = "Economy")
	void AddCash(int64 Amount);

	/** Deducts funds from player wallet with strict overdraft prevention */
	UFUNCTION(BlueprintCallable, Category = "Economy")
	bool DeductCash(int64 Amount);

	UFUNCTION(BlueprintPure, Category = "Economy")
	int64 GetCashBalance() const { return CurrentCash; }

	UFUNCTION(BlueprintPure, Category = "Economy")
	bool HasEnoughCash(int64 RequiredAmount) const { return CurrentCash >= RequiredAmount; }

	UPROPERTY(BlueprintAssignable, Category = "Economy|Events")
	FOnCashBalanceChanged OnCashChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Economy")
	int64 CurrentCash;
};
