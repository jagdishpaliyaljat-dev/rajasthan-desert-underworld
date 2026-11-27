// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "RajasthanWorldStreamingSubsystem.generated.h"

UENUM(BlueprintType)
enum class EJaipurEnvironmentQualityTier : uint8
{
	VeryLow UMETA(DisplayName = "Very Low (80m Draw, No Shadows, 30FPS)"),
	Low UMETA(DisplayName = "Low (150m Draw, Simple CSM, 30FPS)"),
	Medium UMETA(DisplayName = "Medium (250m Draw, Standard CSM, 45FPS)"),
	High UMETA(DisplayName = "High (400m Draw, High Density, 60FPS)"),
	Ultra UMETA(DisplayName = "Ultra (650m Draw, Mobile HDR, 60FPS)")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQualityTierChanged, EJaipurEnvironmentQualityTier, NewTier);

/**
 * Mobile-First Level Streaming and Environmental LOD Subsystem for Jaipur Open World
 */
UCLASS()
class RAJASTHANCORE_API URajasthanWorldStreamingSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	URajasthanWorldStreamingSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Applies environmental quality tier with tailored draw distances and streaming bounds */
	UFUNCTION(BlueprintCallable, Category = "Streaming|Scalability")
	void ApplyEnvironmentQualityTier(EJaipurEnvironmentQualityTier TargetTier);

	UFUNCTION(BlueprintPure, Category = "Streaming|Scalability")
	EJaipurEnvironmentQualityTier GetCurrentQualityTier() const { return CurrentQualityTier; }

	UFUNCTION(BlueprintPure, Category = "Streaming|Distance")
	float GetCullingDistanceMeters() const { return CullingDistanceMeters; }

	UFUNCTION(BlueprintPure, Category = "Streaming|Distance")
	int32 GetMaxActiveStreamingCells() const { return MaxActiveStreamingCells; }

	UPROPERTY(BlueprintAssignable, Category = "Streaming|Events")
	FOnQualityTierChanged OnQualityTierChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Streaming")
	EJaipurEnvironmentQualityTier CurrentQualityTier;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Streaming")
	float CullingDistanceMeters;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Streaming")
	int32 MaxActiveStreamingCells;
};
