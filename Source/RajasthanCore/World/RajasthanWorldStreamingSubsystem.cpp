// Copyright Epic Games, Inc. All Rights Reserved.

#include "World/RajasthanWorldStreamingSubsystem.h"

URajasthanWorldStreamingSubsystem::URajasthanWorldStreamingSubsystem()
	: CurrentQualityTier(EJaipurEnvironmentQualityTier::Medium)
	, CullingDistanceMeters(250.0f)
	, MaxActiveStreamingCells(4)
{
}

void URajasthanWorldStreamingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	ApplyEnvironmentQualityTier(EJaipurEnvironmentQualityTier::Medium);
	UE_LOG(LogTemp, Log, TEXT("RajasthanWorldStreamingSubsystem initialized for mobile level management."));
}

void URajasthanWorldStreamingSubsystem::ApplyEnvironmentQualityTier(EJaipurEnvironmentQualityTier TargetTier)
{
	CurrentQualityTier = TargetTier;

	switch (CurrentQualityTier)
	{
	case EJaipurEnvironmentQualityTier::VeryLow:
		CullingDistanceMeters = 80.0f;
		MaxActiveStreamingCells = 2;
		break;
	case EJaipurEnvironmentQualityTier::Low:
		CullingDistanceMeters = 150.0f;
		MaxActiveStreamingCells = 3;
		break;
	case EJaipurEnvironmentQualityTier::Medium:
		CullingDistanceMeters = 250.0f;
		MaxActiveStreamingCells = 4;
		break;
	case EJaipurEnvironmentQualityTier::High:
		CullingDistanceMeters = 400.0f;
		MaxActiveStreamingCells = 6;
		break;
	case EJaipurEnvironmentQualityTier::Ultra:
		CullingDistanceMeters = 650.0f;
		MaxActiveStreamingCells = 8;
		break;
	}

	OnQualityTierChanged.Broadcast(CurrentQualityTier);
	UE_LOG(LogTemp, Log, TEXT("Jaipur Environment Quality set to tier %d (Culling: %.1fm, Cells: %d)"),
		static_cast<uint8>(CurrentQualityTier), CullingDistanceMeters, MaxActiveStreamingCells);
}
