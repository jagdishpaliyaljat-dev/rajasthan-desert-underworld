// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/PlayerCustomizationComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

UPlayerCustomizationComponent::UPlayerCustomizationComponent()
	: BaseBodyMesh(nullptr)
	, HairMesh(nullptr)
	, TurbanMesh(nullptr)
	, TorsoMesh(nullptr)
	, LegsMesh(nullptr)
	, FeetMesh(nullptr)
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPlayerCustomizationComponent::InitializeModularMeshes(
	USkeletalMeshComponent* InBaseBodyMesh,
	USkeletalMeshComponent* InHairMesh,
	USkeletalMeshComponent* InTurbanMesh,
	USkeletalMeshComponent* InTorsoMesh,
	USkeletalMeshComponent* InLegsMesh,
	USkeletalMeshComponent* InFeetMesh)
{
	BaseBodyMesh = InBaseBodyMesh;
	HairMesh = InHairMesh;
	TurbanMesh = InTurbanMesh;
	TorsoMesh = InTorsoMesh;
	LegsMesh = InLegsMesh;
	FeetMesh = InFeetMesh;

	// In UE5, SetLeaderPoseComponent synchronizes all modular body parts with BaseBody bones at zero CPU cost
	if (BaseBodyMesh)
	{
		if (HairMesh) HairMesh->SetLeaderPoseComponent(BaseBodyMesh);
		if (TurbanMesh) TurbanMesh->SetLeaderPoseComponent(BaseBodyMesh);
		if (TorsoMesh) TorsoMesh->SetLeaderPoseComponent(BaseBodyMesh);
		if (LegsMesh) LegsMesh->SetLeaderPoseComponent(BaseBodyMesh);
		if (FeetMesh) FeetMesh->SetLeaderPoseComponent(BaseBodyMesh);
	}

	ApplyAppearance(CurrentAppearance);
}

void UPlayerCustomizationComponent::ApplyAppearance(const FRajasthanCharacterAppearance& InAppearance)
{
	CurrentAppearance = InAppearance;
	UpdateMaterialParameters();
	OnAppearanceUpdated.Broadcast(CurrentAppearance);
}

void UPlayerCustomizationComponent::SetTurbanStyle(int32 TurbanStyleIndex, FLinearColor TurbanColor)
{
	CurrentAppearance.TurbanIndex = TurbanStyleIndex;
	CurrentAppearance.PrimaryColor = TurbanColor;
	ApplyAppearance(CurrentAppearance);
}

void UPlayerCustomizationComponent::SetOutfit(ERajasthanOutfitCategory Category, FLinearColor PrimaryTint)
{
	CurrentAppearance.OutfitCategory = Category;
	CurrentAppearance.PrimaryColor = PrimaryTint;
	ApplyAppearance(CurrentAppearance);
}

void UPlayerCustomizationComponent::UpdateMaterialParameters()
{
	// Tint materials dynamically on modular components
	auto ApplyTintToMesh = [](USkeletalMeshComponent* MeshComp, FName ParamName, const FLinearColor& Color)
	{
		if (!MeshComp) return;
		for (int32 MatIdx = 0; MatIdx < MeshComp->GetNumMaterials(); ++MatIdx)
		{
			UMaterialInstanceDynamic* DynMat = MeshComp->CreateDynamicMaterialInstance(MatIdx);
			if (DynMat)
			{
				DynMat->SetVectorParameterValue(ParamName, Color);
			}
		}
	};

	ApplyTintToMesh(BaseBodyMesh, FName("SkinToneColor"), CurrentAppearance.SkinTone);
	ApplyTintToMesh(TorsoMesh, FName("PrimaryColor"), CurrentAppearance.PrimaryColor);
	ApplyTintToMesh(TurbanMesh, FName("SafaColor"), CurrentAppearance.PrimaryColor);
}
