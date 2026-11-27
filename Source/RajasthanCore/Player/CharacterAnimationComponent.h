// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterAnimationComponent.generated.h"

class UAnimMontage;
class ACharacter;

UENUM(BlueprintType)
enum class ERajasthanActionMontage : uint8
{
	AttackMelee UMETA(DisplayName = "Melee Attack / Punch"),
	InteractDoor UMETA(DisplayName = "Open Door / Gate"),
	EnterVehicleDriver UMETA(DisplayName = "Enter Vehicle Driver Seat"),
	ExitVehicleDriver UMETA(DisplayName = "Exit Vehicle"),
	MantleLedge UMETA(DisplayName = "Climb / Mantle Ledge"),
	HitReaction UMETA(DisplayName = "Take Damage Flinch")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMontageCompletedEvent, ERajasthanActionMontage, CompletedAction);

/**
 * Modular Animation Component for Character Action Montages and Mobile LOD Optimization
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API UCharacterAnimationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCharacterAnimationComponent();

	/** Plays requested gameplay action montage with safe blend times */
	UFUNCTION(BlueprintCallable, Category = "Animation|Montage")
	bool PlayActionMontage(ERajasthanActionMontage ActionType);

	/** Configurable Montages */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Animation|Montages")
	TObjectPtr<UAnimMontage> MeleeAttackMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Animation|Montages")
	TObjectPtr<UAnimMontage> InteractDoorMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Animation|Montages")
	TObjectPtr<UAnimMontage> EnterVehicleMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Animation|Montages")
	TObjectPtr<UAnimMontage> ExitVehicleMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Animation|Montages")
	TObjectPtr<UAnimMontage> MantleMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Animation|Montages")
	TObjectPtr<UAnimMontage> HitReactionMontage;

	UPROPERTY(BlueprintAssignable, Category = "Animation|Events")
	FOnMontageCompletedEvent OnMontageCompleted;

protected:
	UPROPERTY(Transient)
	TObjectPtr<ACharacter> CharacterOwner;
};
