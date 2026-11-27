// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RajasthanVehicleDamageComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleCriticalState, bool, bIsOnFire);

/**
 * Vehicle Damage & Collision Component managing health, visual deformation, and fire
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanVehicleDamageComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanVehicleDamageComponent();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Damage")
	void ApplyCollisionDamage(float ImpactForce);

	UFUNCTION(BlueprintCallable, Category = "Vehicle|Damage")
	void RepairVehicle();

	UFUNCTION(BlueprintPure, Category = "Vehicle|Damage")
	float GetHealthPercent() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Damage")
	bool IsVehicleWrecked() const { return CurrentHealth <= 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Damage")
	bool IsEngineSmoking() const { return GetHealthPercent() <= 0.30f && CurrentHealth > 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Vehicle|Damage")
	bool IsEngineOnFire() const { return GetHealthPercent() <= 0.10f && CurrentHealth > 0.0f; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Vehicle|Damage")
	float MaxHealth = 1000.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Damage")
	float CurrentHealth = 1000.0f;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnVehicleHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle|Events")
	FOnVehicleCriticalState OnCriticalStateChanged;
};
