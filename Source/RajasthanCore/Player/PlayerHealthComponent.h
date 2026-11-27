// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedEvent, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnArmorChangedEvent, float, CurrentArmor, float, MaxArmor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerDiedEvent, AActor*, DamageCauser);

/**
 * Modular Health and Armor Component with Mobile-Optimized Regeneration
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API UPlayerHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerHealthComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Applies incoming damage with armor absorption */
	UFUNCTION(BlueprintCallable, Category = "Health")
	float ApplyDamage(float DamageAmount, AActor* DamageCauser);

	/** Restores health points */
	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float HealAmount);

	/** Restores armor points */
	UFUNCTION(BlueprintCallable, Category = "Health")
	void AddArmor(float ArmorAmount);

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealthPercent() const { return (MaxHealth > 0.0f) ? (CurrentHealth / MaxHealth) : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetArmor() const { return CurrentArmor; }

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetArmorPercent() const { return (MaxArmor > 0.0f) ? (CurrentArmor / MaxArmor) : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsAlive() const { return CurrentHealth > 0.0f; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Health|Config")
	float MaxHealth;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Health|Config")
	float MaxArmor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Health|Config")
	float ArmorAbsorptionRatio; // 0.70 = 70% absorbed by armor

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Health|Regeneration")
	bool bEnableHealthRegen;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Health|Regeneration")
	float HealthRegenRate; // HP per second

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Health|Regeneration")
	float HealthRegenDelay; // Seconds after damage before regen starts

	UPROPERTY(BlueprintAssignable, Category = "Health|Events")
	FOnHealthChangedEvent OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Health|Events")
	FOnArmorChangedEvent OnArmorChanged;

	UPROPERTY(BlueprintAssignable, Category = "Health|Events")
	FOnPlayerDiedEvent OnDied;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health|State")
	float CurrentHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health|State")
	float CurrentArmor;

	float TimeSinceLastDamage;
};
