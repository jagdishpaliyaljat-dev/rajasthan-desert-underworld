// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagContainer.h"
#include "Player/RajasthanInteractableInterface.h"
#include "RajasthanNPCCharacter.generated.h"

UENUM(BlueprintType)
enum class ERajasthanNPCAwarenessState : uint8
{
	Idle UMETA(DisplayName = "Idle / Roaming"),
	Talking UMETA(DisplayName = "In Conversation"),
	Fleeing UMETA(DisplayName = "Fleeing Danger"),
	Combat UMETA(DisplayName = "Engaged in Combat")
};

/**
 * Base Open-World NPC for Citizens, Cartel Members, and Police Officers
 */
UCLASS()
class RAJASTHANCORE_API ARajasthanNPCCharacter : public ACharacter, public IRajasthanInteractableInterface
{
	GENERATED_BODY()

public:
	ARajasthanNPCCharacter();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Faction")
	FGameplayTag FactionTag;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NPC|State")
	ERajasthanNPCAwarenessState AwarenessState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Dialogue")
	TArray<FText> AmbientDialogueLines;

	UFUNCTION(BlueprintCallable, Category = "NPC|State")
	void SetAwarenessState(ERajasthanNPCAwarenessState NewState);

	UFUNCTION(BlueprintCallable, Category = "NPC|Interaction")
	FText GetRandomDialogueLine() const;

	/** IRajasthanInteractableInterface Implementation */
	virtual FText GetInteractionPrompt_Implementation(APawn* Interactor) override;
	virtual bool CanInteract_Implementation(APawn* Interactor) override;
	virtual bool PerformInteraction_Implementation(APawn* Interactor) override;
};
