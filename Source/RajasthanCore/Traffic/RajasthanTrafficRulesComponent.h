// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Traffic/RajasthanTrafficTypes.h"
#include "RajasthanTrafficRulesComponent.generated.h"

UENUM(BlueprintType)
enum class ERajasthanDriverBehaviorStyle : uint8
{
	LawAbiding UMETA(DisplayName = "Standard Law Abiding (85% of traffic)"),
	Aggressive UMETA(DisplayName = "Aggressive / Impatient (10% of traffic)"),
	Cautious UMETA(DisplayName = "Cautious / Slow (5% of traffic)")
};

/**
 * Traffic Rules & Behavioral Personality Component for Open-World Vehicles
 * Handles Indian Drive-On-Left compliance, right-of-way, driver style variation, and dilemma-zone decisions.
 */
UCLASS(ClassGroup = (Traffic), meta = (BlueprintSpawnableComponent))
class RAJASTHANCORE_API URajasthanTrafficRulesComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URajasthanTrafficRulesComponent();

	virtual void BeginPlay() override;

	/** Initializes randomized driver personality style based on real-world Indian urban traffic ratios */
	UFUNCTION(BlueprintCallable, Category = "Traffic|Rules")
	void RandomizeDriverStyle();

	/** Calculates target cruise speed given posted speed limit and driver personality */
	UFUNCTION(BlueprintPure, Category = "Traffic|Rules")
	float CalculateTargetSpeed(float PostedSpeedLimitKmph) const;

	/** Calculates desired following distance to preceding vehicle based on current speed and driver style */
	UFUNCTION(BlueprintPure, Category = "Traffic|Rules")
	float CalculateDesiredFollowingDistance(float CurrentSpeedKmph) const;

	/** Evaluates whether vehicle should stop or clear intersection when signal turns Yellow (Dilemma Zone) */
	UFUNCTION(BlueprintPure, Category = "Traffic|Rules")
	bool ShouldStopForYellowSignal(float DistanceToStopLineMeters, float CurrentSpeedKmph, float YellowDurationRemainingSec) const;

	/** Determines if vehicle should yield at an uncontrolled intersection or roundabout */
	UFUNCTION(BlueprintPure, Category = "Traffic|Rules")
	bool ShouldYieldAtUncontrolledJunction(bool bIsInsideRoundabout, bool bOtherVehicleHasRightOfWay) const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Rules")
	ERajasthanDriverBehaviorStyle BehaviorStyle = ERajasthanDriverBehaviorStyle::LawAbiding;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Rules")
	float SpeedVarianceMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Rules")
	float HeadwayVarianceMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Rules")
	float HornImpatienceThresholdSec = 5.0f; // Seconds stuck before honking
};
