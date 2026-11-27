// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerInteractionComponent.generated.h"

class APawn;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractionPromptChanged, bool, bCanInteract, FText, PromptText);

/**
 * Contextual Interaction Component for Player Character
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAJASTHANCORE_API UPlayerInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerInteractionComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Executes contextual interaction with currently focused interactable */
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool TriggerInteraction();

	UFUNCTION(BlueprintPure, Category = "Interaction")
	bool HasFocusedInteractable() const { return CurrentInteractableActor != nullptr; }

	UFUNCTION(BlueprintPure, Category = "Interaction")
	AActor* GetFocusedInteractableActor() const { return CurrentInteractableActor; }

	UFUNCTION(BlueprintPure, Category = "Interaction")
	FText GetCurrentPromptText() const { return CurrentPromptText; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Interaction|Config")
	float InteractionRange;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Interaction|Config")
	float InteractionRadius; // Sphere sweep radius

	UPROPERTY(BlueprintAssignable, Category = "Interaction|Events")
	FOnInteractionPromptChanged OnInteractionPromptChanged;

protected:
	void ScanForInteractables();

	UPROPERTY(Transient)
	TObjectPtr<AActor> CurrentInteractableActor;

	FText CurrentPromptText;
};
