// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerCustomizationComponent.generated.h"

class USkeletalMeshComponent;
class USkeletalMesh;
class UMaterialInterface;

UENUM(BlueprintType)
enum class ERajasthanOutfitCategory : uint8
{
	ModernCasual UMETA(DisplayName = "Modern Street Casual (Jeans & Shirt)"),
	MarwarTraditional UMETA(DisplayName = "Marwari Royal (Kurta, Dhoti & Pagri)"),
	DesertSmuggler UMETA(DisplayName = "Thar Desert Smuggler (Keffiyeh & Leather Vest)"),
	UnderworldFormal UMETA(DisplayName = "Cartel Kingpin (Silk Bandhgala Suit)")
};

USTRUCT(BlueprintType)
struct FRajasthanCharacterAppearance
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	int32 HairstyleIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	int32 FacialHairIndex = 1; // Classic Rajasthani mustache by default

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	int32 TurbanIndex = 0; // 0 = None, 1 = Jodhpuri Safa, 2 = Mewari Pagri

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	ERajasthanOutfitCategory OutfitCategory = ERajasthanOutfitCategory::ModernCasual;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	FLinearColor PrimaryColor = FLinearColor(0.85f, 0.35f, 0.15f); // Saffron / Kesariya

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
	FLinearColor SkinTone = FLinearColor(0.72f, 0.52f, 0.40f); // Warm Indian Wheatish/Olive
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAppearanceUpdatedEvent, const FRajasthanCharacterAppearance&, NewAppearance);

/**
 * Modular Character Customization Component with Leader-Pose Skeletal Sync and Material Color Tinting
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API UPlayerCustomizationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerCustomizationComponent();

	/** Binds body mesh components and initializes Leader Pose for mobile skeletal mesh sharing */
	UFUNCTION(BlueprintCallable, Category = "Customization")
	void InitializeModularMeshes(
		USkeletalMeshComponent* InBaseBodyMesh,
		USkeletalMeshComponent* InHairMesh,
		USkeletalMeshComponent* InTurbanMesh,
		USkeletalMeshComponent* InTorsoMesh,
		USkeletalMeshComponent* InLegsMesh,
		USkeletalMeshComponent* InFeetMesh
	);

	/** Applies chosen customization options */
	UFUNCTION(BlueprintCallable, Category = "Customization")
	void ApplyAppearance(const FRajasthanCharacterAppearance& InAppearance);

	UFUNCTION(BlueprintCallable, Category = "Customization")
	void SetTurbanStyle(int32 TurbanStyleIndex, FLinearColor TurbanColor);

	UFUNCTION(BlueprintCallable, Category = "Customization")
	void SetOutfit(ERajasthanOutfitCategory Category, FLinearColor PrimaryTint);

	UFUNCTION(BlueprintPure, Category = "Customization")
	const FRajasthanCharacterAppearance& GetCurrentAppearance() const { return CurrentAppearance; }

	UPROPERTY(BlueprintAssignable, Category = "Customization|Events")
	FOnAppearanceUpdatedEvent OnAppearanceUpdated;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Customization")
	FRajasthanCharacterAppearance CurrentAppearance;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> BaseBodyMesh;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> HairMesh;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> TurbanMesh;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> TorsoMesh;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> LegsMesh;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> FeetMesh;

	void UpdateMaterialParameters();
};
