// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerStaminaComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChangedEvent, float, CurrentStamina, float, MaxStamina);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnExhaustionStateChangedEvent, bool, bIsExhausted);

/**
 * Modular Stamina and Sprint Energy Component
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API UPlayerStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerStaminaComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Drains stamina during active sprinting */
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	bool ConsumeSprintStamina(float DeltaTime);

	/** Consumes stamina on jump action */
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	bool ConsumeJumpStamina();

	/** Restores stamina points */
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void RecoverStamina(float DeltaTime);

	UFUNCTION(BlueprintPure, Category = "Stamina")
	float GetStamina() const { return CurrentStamina; }

	UFUNCTION(BlueprintPure, Category = "Stamina")
	float GetStaminaPercent() const { return (MaxStamina > 0.0f) ? (CurrentStamina / MaxStamina) : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Stamina")
	bool CanSprint() const { return !bIsExhausted && (CurrentStamina > 5.0f); }

	UFUNCTION(BlueprintPure, Category = "Stamina")
	bool IsExhausted() const { return bIsExhausted; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stamina|Config")
	float MaxStamina;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stamina|Config")
	float SprintDrainRate; // Stamina per second

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stamina|Config")
	float JumpCost;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stamina|Config")
	float StaminaRegenRate; // Stamina per second

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stamina|Config")
	float ExhaustionRecoveryThreshold; // Minimum stamina required to sprint again after exhaustion

	UPROPERTY(BlueprintAssignable, Category = "Stamina|Events")
	FOnStaminaChangedEvent OnStaminaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Stamina|Events")
	FOnExhaustionStateChangedEvent OnExhaustionStateChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stamina|State")
	float CurrentStamina;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stamina|State")
	bool bIsExhausted;

	float DelayTimer;
};
