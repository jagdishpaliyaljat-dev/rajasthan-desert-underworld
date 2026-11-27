// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/PlayerInteractionComponent.h"
#include "Player/RajasthanInteractableInterface.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

UPlayerInteractionComponent::UPlayerInteractionComponent()
	: InteractionRange(250.0f)
	, InteractionRadius(40.0f)
	, CurrentInteractableActor(nullptr)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.15f; // Scan throttled to ~6 Hz for mobile CPU optimization
}

void UPlayerInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	ScanForInteractables();
}

void UPlayerInteractionComponent::ScanForInteractables()
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn || !GetWorld())
	{
		return;
	}

	const FVector Start = OwnerPawn->GetActorLocation() + FVector(0, 0, 40.0f);
	const FVector End = Start + (OwnerPawn->GetActorForwardVector() * InteractionRange);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerPawn);

	TArray<FHitResult> HitResults;
	FCollisionShape SweepShape = FCollisionShape::MakeSphere(InteractionRadius);

	AActor* BestInteractable = nullptr;
	FText BestPrompt = FText::GetEmpty();

	if (GetWorld()->SweepMultiByChannel(HitResults, Start, End, FQuat::Identity, ECC_Visibility, SweepShape, QueryParams))
	{
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			if (HitActor && HitActor->GetClass()->ImplementsInterface(URajasthanInteractableInterface::StaticClass()))
			{
				if (IRajasthanInteractableInterface::Execute_CanInteract(HitActor, OwnerPawn))
				{
					BestInteractable = HitActor;
					BestPrompt = IRajasthanInteractableInterface::Execute_GetInteractionPrompt(HitActor, OwnerPawn);
					break;
				}
			}
		}
	}

	if (CurrentInteractableActor != BestInteractable || !CurrentPromptText.EqualTo(BestPrompt))
	{
		CurrentInteractableActor = BestInteractable;
		CurrentPromptText = BestPrompt;
		OnInteractionPromptChanged.Broadcast(CurrentInteractableActor != nullptr, CurrentPromptText);
	}
}

bool UPlayerInteractionComponent::TriggerInteraction()
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (CurrentInteractableActor && OwnerPawn)
	{
		if (IRajasthanInteractableInterface::Execute_CanInteract(CurrentInteractableActor, OwnerPawn))
		{
			return IRajasthanInteractableInterface::Execute_PerformInteraction(CurrentInteractableActor, OwnerPawn);
		}
	}
	return false;
}
