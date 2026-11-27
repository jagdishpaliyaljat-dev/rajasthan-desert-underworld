// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/PlayerStaminaComponent.h"

UPlayerStaminaComponent::UPlayerStaminaComponent()
	: MaxStamina(100.0f)
	, SprintDrainRate(14.0f)
	, JumpCost(10.0f)
	, StaminaRegenRate(12.0f)
	, ExhaustionRecoveryThreshold(25.0f)
	, CurrentStamina(100.0f)
	, bIsExhausted(false)
	, DelayTimer(0.0f)
{
	PrimaryComponentTick.bCanEverTick = false; // Managed by Character/Movement tick for zero overhead
}

void UPlayerStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentStamina = MaxStamina;
	bIsExhausted = false;
}

void UPlayerStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

bool UPlayerStaminaComponent::ConsumeSprintStamina(float DeltaTime)
{
	if (bIsExhausted || CurrentStamina <= 0.0f)
	{
		return false;
	}

	DelayTimer = 0.8f; // Delay before stamina starts refilling
	CurrentStamina = FMath::Clamp(CurrentStamina - (SprintDrainRate * DeltaTime), 0.0f, MaxStamina);
	OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);

	if (CurrentStamina <= 0.0f)
	{
		bIsExhausted = true;
		OnExhaustionStateChanged.Broadcast(true);
		return false;
	}

	return true;
}

bool UPlayerStaminaComponent::ConsumeJumpStamina()
{
	if (CurrentStamina < JumpCost)
	{
		return false;
	}

	DelayTimer = 1.0f;
	CurrentStamina = FMath::Clamp(CurrentStamina - JumpCost, 0.0f, MaxStamina);
	OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);

	if (CurrentStamina <= 0.0f)
	{
		bIsExhausted = true;
		OnExhaustionStateChanged.Broadcast(true);
	}

	return true;
}

void UPlayerStaminaComponent::RecoverStamina(float DeltaTime)
{
	if (DelayTimer > 0.0f)
	{
		DelayTimer -= DeltaTime;
		return;
	}

	if (CurrentStamina < MaxStamina)
	{
		CurrentStamina = FMath::Clamp(CurrentStamina + (StaminaRegenRate * DeltaTime), 0.0f, MaxStamina);
		OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);

		if (bIsExhausted && CurrentStamina >= ExhaustionRecoveryThreshold)
		{
			bIsExhausted = false;
			OnExhaustionStateChanged.Broadcast(false);
		}
	}
}
