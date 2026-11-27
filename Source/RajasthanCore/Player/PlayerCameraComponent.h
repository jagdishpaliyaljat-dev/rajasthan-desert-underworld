// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerCameraComponent.generated.h"

class USpringArmComponent;
class UCameraComponent;

/**
 * Advanced Third-Person Camera Component with Anti-Clipping, Indoor Detection, and Touch Sensitivity
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API UPlayerCameraComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerCameraComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Links external SpringArm and Camera */
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void InitializeCameraHierarchy(USpringArmComponent* InSpringArm, UCameraComponent* InCamera);

	/** Adds rotational touch delta with customizable sensitivity */
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void AddCameraLookDelta(float YawDelta, float PitchDelta);

	/** Sets camera mode for indoors vs outdoors */
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetIndoorMode(bool bIsIndoor);

	/** Zooms camera smoothly between Min/Max target distances */
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetZoomLevel(float ZoomRatio); // 0.0 = Closest, 1.0 = Furthest

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Distance")
	float OutdoorTargetArmLength;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Distance")
	float IndoorTargetArmLength;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Distance")
	float MinArmLength;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Distance")
	float MaxArmLength;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Sensitivity")
	float TouchYawSensitivity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Sensitivity")
	float TouchPitchSensitivity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Collision")
	float ProbeSize; // Anti-clipping sphere radius

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Camera|Interpolation")
	float DistanceInterpSpeed;

protected:
	UPROPERTY(Transient)
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(Transient)
	TObjectPtr<UCameraComponent> Camera;

	bool bIsIndoors;
	float DesiredArmLength;
};
