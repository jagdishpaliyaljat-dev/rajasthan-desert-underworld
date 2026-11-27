// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficRulesComponent.h"

URajasthanTrafficRulesComponent::URajasthanTrafficRulesComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	RandomizeDriverStyle();
}

void URajasthanTrafficRulesComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URajasthanTrafficRulesComponent::RandomizeDriverStyle()
{
	const float Roll = FMath::FRandRange(0.0f, 100.0f);

	if (Roll < 85.0f)
	{
		// 85% Standard Law-Abiding Indian Driver
		BehaviorStyle = ERajasthanDriverBehaviorStyle::LawAbiding;
		SpeedVarianceMultiplier = FMath::FRandRange(0.95f, 1.05f);
		HeadwayVarianceMultiplier = 1.0f;
		HornImpatienceThresholdSec = 6.0f;
	}
	else if (Roll < 95.0f)
	{
		// 10% Aggressive / Impatient Driver (Speeding, close tailgating, honks)
		BehaviorStyle = ERajasthanDriverBehaviorStyle::Aggressive;
		SpeedVarianceMultiplier = FMath::FRandRange(1.10f, 1.25f);
		HeadwayVarianceMultiplier = 0.65f;
		HornImpatienceThresholdSec = 2.5f;
	}
	else
	{
		// 5% Cautious / Slow Driver (Elderly / heavily loaded commercial)
		BehaviorStyle = ERajasthanDriverBehaviorStyle::Cautious;
		SpeedVarianceMultiplier = FMath::FRandRange(0.75f, 0.88f);
		HeadwayVarianceMultiplier = 1.4f;
		HornImpatienceThresholdSec = 12.0f;
	}
}

float URajasthanTrafficRulesComponent::CalculateTargetSpeed(float PostedSpeedLimitKmph) const
{
	return FMath::Clamp(PostedSpeedLimitKmph * SpeedVarianceMultiplier, 15.0f, 140.0f);
}

float URajasthanTrafficRulesComponent::CalculateDesiredFollowingDistance(float CurrentSpeedKmph) const
{
	// Desired Distance = Standstill Buffer + (Speed * HeadwayTime)
	const float SpeedMetersPerSec = (CurrentSpeedKmph * 1000.0f) / 3600.0f;
	const float BaseHeadwaySec = 1.8f * HeadwayVarianceMultiplier;
	const float StandstillBuffer = 3.5f; // 3.5 meters

	return StandstillBuffer + (SpeedMetersPerSec * BaseHeadwaySec);
}

bool URajasthanTrafficRulesComponent::ShouldStopForYellowSignal(float DistanceToStopLineMeters, float CurrentSpeedKmph, float YellowDurationRemainingSec) const
{
	if (CurrentSpeedKmph < 5.0f)
	{
		return true; // Already stopped
	}

	const float SpeedMetersPerSec = (CurrentSpeedKmph * 1000.0f) / 3600.0f;
	const float TimeToStopLine = DistanceToStopLineMeters / FMath::Max(1.0f, SpeedMetersPerSec);

	// If vehicle can clear the stop line within yellow duration, it proceeds
	if (TimeToStopLine <= YellowDurationRemainingSec)
	{
		return false; // Proceed through intersection
	}

	// Calculate required deceleration to stop: a = v^2 / (2 * d)
	if (DistanceToStopLineMeters > 0.1f)
	{
		const float RequiredDecel = (SpeedMetersPerSec * SpeedMetersPerSec) / (2.0f * DistanceToStopLineMeters);
		// Normal braking comfort limit is ~5 m/s^2
		if (RequiredDecel <= 5.5f)
		{
			return true; // Comfortable stop
		}
	}

	// In the dilemma zone (cannot stop comfortably and cannot clear before red):
	// Aggressive drivers punch through, cautious stop
	return BehaviorStyle == ERajasthanDriverBehaviorStyle::Cautious;
}

bool URajasthanTrafficRulesComponent::ShouldYieldAtUncontrolledJunction(bool bIsInsideRoundabout, bool bOtherVehicleHasRightOfWay) const
{
	// Vehicles already circulating inside a roundabout have absolute right of way
	if (bIsInsideRoundabout)
	{
		return false;
	}

	return bOtherVehicleHasRightOfWay;
}
