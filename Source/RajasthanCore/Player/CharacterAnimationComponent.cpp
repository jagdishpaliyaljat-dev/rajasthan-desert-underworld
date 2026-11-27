// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/CharacterAnimationComponent.h"
#include "GameFramework/Character.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"

UCharacterAnimationComponent::UCharacterAnimationComponent()
	: MeleeAttackMontage(nullptr)
	, InteractDoorMontage(nullptr)
	, EnterVehicleMontage(nullptr)
	, ExitVehicleMontage(nullptr)
	, MantleMontage(nullptr)
	, HitReactionMontage(nullptr)
	, CharacterOwner(nullptr)
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UCharacterAnimationComponent::PlayActionMontage(ERajasthanActionMontage ActionType)
{
	if (!CharacterOwner)
	{
		CharacterOwner = Cast<ACharacter>(GetOwner());
	}

	if (!CharacterOwner || !CharacterOwner->GetMesh())
	{
		return false;
	}

	UAnimInstance* AnimInst = CharacterOwner->GetMesh()->GetAnimInstance();
	if (!AnimInst)
	{
		return false;
	}

	UAnimMontage* MontageToPlay = nullptr;
	switch (ActionType)
	{
	case ERajasthanActionMontage::AttackMelee:
		MontageToPlay = MeleeAttackMontage;
		break;
	case ERajasthanActionMontage::InteractDoor:
		MontageToPlay = InteractDoorMontage;
		break;
	case ERajasthanActionMontage::EnterVehicleDriver:
		MontageToPlay = EnterVehicleMontage;
		break;
	case ERajasthanActionMontage::ExitVehicleDriver:
		MontageToPlay = ExitVehicleMontage;
		break;
	case ERajasthanActionMontage::MantleLedge:
		MontageToPlay = MantleMontage;
		break;
	case ERajasthanActionMontage::HitReaction:
		MontageToPlay = HitReactionMontage;
		break;
	}

	if (MontageToPlay)
	{
		const float Duration = AnimInst->Montage_Play(MontageToPlay);
		return Duration > 0.0f;
	}

	return false;
}
