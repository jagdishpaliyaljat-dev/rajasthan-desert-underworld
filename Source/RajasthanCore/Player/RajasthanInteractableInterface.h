// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RajasthanInteractableInterface.generated.h"

class APawn;

UINTERFACE(MinimalAPI, Blueprintable)
class URajasthanInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Universal Interaction Interface for Doors, Vehicles, NPCs, Pickups, and Mission Objects
 */
class RAJASTHANCORE_API IRajasthanInteractableInterface
{
	GENERATED_BODY()

public:
	/** Returns the contextual action text (e.g. "Talk to Bhairon Singh", "Enter Thar SUV", "Loot Contraband") */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	FText GetInteractionPrompt(APawn* Interactor);

	/** Determines if interactor currently qualifies for interaction */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	bool CanInteract(APawn* Interactor);

	/** Executes the interaction logic */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	bool PerformInteraction(APawn* Interactor);
};
