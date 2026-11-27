// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/PlayerHealthComponent.h"
#include "GameFramework/Actor.h"

UPlayerHealthComponent::UPlayerHealthComponent()
	: MaxHealth(100.0f)
	, MaxArmor(100.0f)
	, ArmorAbsorptionRatio(0.70f)
	, bEnableHealthRegen(true)
	, HealthRegenRate(3.0f)
	, HealthRegenDelay(5.0f)
	, CurrentHealth(100.0f)
	, CurrentArmor(0.0f)
	, TimeSinceLastDamage(0.0f)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.2f; // Low-frequency tick for mobile optimization
}

void UPlayerHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	CurrentArmor = 0.0f;
	TimeSinceLastDamage = HealthRegenDelay;
}

void UPlayerHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsAlive())
	{
		return;
	}

	TimeSinceLastDamage += DeltaTime;

	// Passive health regeneration when out of combat
	if (bEnableHealthRegen && TimeSinceLastDamage >= HealthRegenDelay && CurrentHealth < MaxHealth)
	{
		CurrentHealth = FMath::Clamp(CurrentHealth + (HealthRegenRate * DeltaTime), 0.0f, MaxHealth);
		OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	}
}

float UPlayerHealthComponent::ApplyDamage(float DamageAmount, AActor* DamageCauser)
{
	if (!IsAlive() || DamageAmount <= 0.0f)
	{
		return 0.0f;
	}

	TimeSinceLastDamage = 0.0f;
	float HealthDamage = DamageAmount;

	// Armor absorbs percentage of damage first
	if (CurrentArmor > 0.0f)
	{
		const float DesiredArmorDamage = DamageAmount * ArmorAbsorptionRatio;
		HealthDamage = DamageAmount * (1.0f - ArmorAbsorptionRatio);

		if (CurrentArmor >= DesiredArmorDamage)
		{
			CurrentArmor -= DesiredArmorDamage;
		}
		else
		{
			// Spillover remaining damage to health
			HealthDamage += (DesiredArmorDamage - CurrentArmor);
			CurrentArmor = 0.0f;
		}
		OnArmorChanged.Broadcast(CurrentArmor, MaxArmor);
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - HealthDamage, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	if (CurrentHealth <= 0.0f)
	{
		OnDied.Broadcast(DamageCauser);
	}

	return HealthDamage;
}

void UPlayerHealthComponent::Heal(float HealAmount)
{
	if (!IsAlive() || HealAmount <= 0.0f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void UPlayerHealthComponent::AddArmor(float ArmorAmount)
{
	if (!IsAlive() || ArmorAmount <= 0.0f)
	{
		return;
	}

	CurrentArmor = FMath::Clamp(CurrentArmor + ArmorAmount, 0.0f, MaxArmor);
	OnArmorChanged.Broadcast(CurrentArmor, MaxArmor);
}
