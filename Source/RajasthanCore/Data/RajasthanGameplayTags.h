// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"

/**
 * Native Gameplay Tags for Rajasthan: The Desert Underworld
 * Organizes gameplay states, abilities, inputs, mission status, and police alerts.
 */
struct RAJASTHANCORE_API FRajasthanGameplayTags
{
public:
	static const FRajasthanGameplayTags& Get() { return GameplayTags; }
	static void InitializeNativeTags();

	// Player State Tags
	FGameplayTag Player_State_OnFoot;
	FGameplayTag Player_State_InVehicle;
	FGameplayTag Player_State_Sprinting;
	FGameplayTag Player_State_Crouching;
	FGameplayTag Player_State_Combat;
	FGameplayTag Player_State_Cover;

	// Input Tags
	FGameplayTag Input_Move;
	FGameplayTag Input_Look;
	FGameplayTag Input_Jump;
	FGameplayTag Input_Sprint;
	FGameplayTag Input_Crouch;
	FGameplayTag Input_Interact;
	FGameplayTag Input_Attack;
	FGameplayTag Input_Aim;
	FGameplayTag Input_Vehicle_Steer;
	FGameplayTag Input_Vehicle_Throttle;
	FGameplayTag Input_Vehicle_Brake;
	FGameplayTag Input_Vehicle_Handbrake;

	// Police / Wanted Tags
	FGameplayTag Police_Wanted_Level0;
	FGameplayTag Police_Wanted_Level1;
	FGameplayTag Police_Wanted_Level2;
	FGameplayTag Police_Wanted_Level3;
	FGameplayTag Police_Wanted_Level4;
	FGameplayTag Police_Wanted_Level5;
	FGameplayTag Police_Status_Searching;
	FGameplayTag Police_Status_Pursuit;

	// Mission Tags
	FGameplayTag Mission_Status_NotStarted;
	FGameplayTag Mission_Status_Active;
	FGameplayTag Mission_Status_Completed;
	FGameplayTag Mission_Status_Failed;

	// Faction Tags
	FGameplayTag Faction_Civilian;
	FGameplayTag Faction_MarwarCartel;
	FGameplayTag Faction_TharSmugglers;
	FGameplayTag Faction_Police;

private:
	static FRajasthanGameplayTags GameplayTags;
};
