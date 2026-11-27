// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "RajasthanVehicleTypes.generated.h"

UENUM(BlueprintType)
enum class ERajasthanVehicleCategory : uint8
{
	SUV UMETA(DisplayName = "4x4 SUV (Thar, Scorpio N, Fortuner, Bolero)"),
	SedanHatchback UMETA(DisplayName = "Sedan / Hatchback (Swift, Creta, Nexon)"),
	Motorcycle UMETA(DisplayName = "Motorcycle (Bullet, Classic 350, Duke, Pulsar, Splendor)"),
	Commercial UMETA(DisplayName = "Commercial / Heavy (Truck, City Bus, Pickup, Auto-Rickshaw, Tractor)"),
	Emergency UMETA(DisplayName = "Emergency (Police SUV, Ambulance)")
};

UENUM(BlueprintType)
enum class ERajasthanTransmissionType : uint8
{
	Automatic UMETA(DisplayName = "Automatic Transmission"),
	Manual UMETA(DisplayName = "Manual Transmission")
};

UENUM(BlueprintType)
enum class ERajasthanGear : int8
{
	Reverse = -1,
	Neutral = 0,
	First = 1,
	Second = 2,
	Third = 3,
	Fourth = 4,
	Fifth = 5,
	Sixth = 6
};

UENUM(BlueprintType)
enum class ERajasthanDrivingSurface : uint8
{
	Asphalt UMETA(DisplayName = "City Asphalt (High Grip)"),
	SandDunes UMETA(DisplayName = "Thar Sand Dunes (Low Grip, High Drag)"),
	GravelDirt UMETA(DisplayName = "Rural Dirt & Gravel (Medium Grip)"),
	RockyTerrain UMETA(DisplayName = "Aravali Rocky Trail (Uneven Bumps)")
};

USTRUCT(BlueprintType)
struct FRajasthanVehiclePerformanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float MaxSpeedKmph = 160.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float Acceleration0To100 = 8.5f; // Seconds

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float MassKg = 1750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float PeakTorqueNm = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float MaxRPM = 6000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float IdleRPM = 800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float BrakeForce = 4500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float HandbrakeForce = 6000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float SteerAngleMax = 38.0f; // Degrees

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float SuspensionStiffness = 35000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float SuspensionDamping = 4500.0f;
};
