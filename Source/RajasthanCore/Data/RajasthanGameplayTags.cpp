// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RajasthanGameplayTags.h"
#include "GameplayTagsManager.h"

FRajasthanGameplayTags FRajasthanGameplayTags::GameplayTags;

void FRajasthanGameplayTags::InitializeNativeTags()
{
	UGameplayTagsManager& Manager = UGameplayTagsManager::Get();

	// Player States
	GameplayTags.Player_State_OnFoot = Manager.AddNativeGameplayTag(
		FName("Player.State.OnFoot"),
		FString("Player is moving on foot")
	);
	GameplayTags.Player_State_InVehicle = Manager.AddNativeGameplayTag(
		FName("Player.State.InVehicle"),
		FString("Player is operating or passenger in vehicle")
	);
	GameplayTags.Player_State_Sprinting = Manager.AddNativeGameplayTag(
		FName("Player.State.Sprinting"),
		FString("Player is sprinting")
	);
	GameplayTags.Player_State_Crouching = Manager.AddNativeGameplayTag(
		FName("Player.State.Crouching"),
		FString("Player is crouching")
	);
	GameplayTags.Player_State_Combat = Manager.AddNativeGameplayTag(
		FName("Player.State.Combat"),
		FString("Player is actively in combat")
	);
	GameplayTags.Player_State_Cover = Manager.AddNativeGameplayTag(
		FName("Player.State.Cover"),
		FString("Player is taking cover behind obstacle")
	);

	// Input Tags
	GameplayTags.Input_Move = Manager.AddNativeGameplayTag(FName("Input.Move"), FString("Move Input Action"));
	GameplayTags.Input_Look = Manager.AddNativeGameplayTag(FName("Input.Look"), FString("Look / Camera Action"));
	GameplayTags.Input_Jump = Manager.AddNativeGameplayTag(FName("Input.Jump"), FString("Jump Action"));
	GameplayTags.Input_Sprint = Manager.AddNativeGameplayTag(FName("Input.Sprint"), FString("Sprint Action"));
	GameplayTags.Input_Crouch = Manager.AddNativeGameplayTag(FName("Input.Crouch"), FString("Crouch Action"));
	GameplayTags.Input_Interact = Manager.AddNativeGameplayTag(FName("Input.Interact"), FString("Context Interaction"));
	GameplayTags.Input_Attack = Manager.AddNativeGameplayTag(FName("Input.Attack"), FString("Attack / Fire Weapon"));
	GameplayTags.Input_Aim = Manager.AddNativeGameplayTag(FName("Input.Aim"), FString("Aim Down Sights"));
	GameplayTags.Input_Vehicle_Steer = Manager.AddNativeGameplayTag(FName("Input.Vehicle.Steer"), FString("Steer Vehicle"));
	GameplayTags.Input_Vehicle_Throttle = Manager.AddNativeGameplayTag(FName("Input.Vehicle.Throttle"), FString("Throttle"));
	GameplayTags.Input_Vehicle_Brake = Manager.AddNativeGameplayTag(FName("Input.Vehicle.Brake"), FString("Foot Brake"));
	GameplayTags.Input_Vehicle_Handbrake = Manager.AddNativeGameplayTag(FName("Input.Vehicle.Handbrake"), FString("Handbrake"));

	// Police Wanted Tags
	GameplayTags.Police_Wanted_Level0 = Manager.AddNativeGameplayTag(FName("Police.Wanted.0"), FString("Clear Wanted Level"));
	GameplayTags.Police_Wanted_Level1 = Manager.AddNativeGameplayTag(FName("Police.Wanted.1"), FString("1 Star - Local Patrol"));
	GameplayTags.Police_Wanted_Level2 = Manager.AddNativeGameplayTag(FName("Police.Wanted.2"), FString("2 Stars - Patrol Units"));
	GameplayTags.Police_Wanted_Level3 = Manager.AddNativeGameplayTag(FName("Police.Wanted.3"), FString("3 Stars - Armed Response"));
	GameplayTags.Police_Wanted_Level4 = Manager.AddNativeGameplayTag(FName("Police.Wanted.4"), FString("4 Stars - Special Task Force"));
	GameplayTags.Police_Wanted_Level5 = Manager.AddNativeGameplayTag(FName("Police.Wanted.5"), FString("5 Stars - Military / SWAT"));
	GameplayTags.Police_Status_Searching = Manager.AddNativeGameplayTag(FName("Police.Status.Searching"), FString("Searching Last Known Position"));
	GameplayTags.Police_Status_Pursuit = Manager.AddNativeGameplayTag(FName("Police.Status.Pursuit"), FString("Active Pursuit"));

	// Mission Tags
	GameplayTags.Mission_Status_NotStarted = Manager.AddNativeGameplayTag(FName("Mission.Status.NotStarted"), FString("Mission not started"));
	GameplayTags.Mission_Status_Active = Manager.AddNativeGameplayTag(FName("Mission.Status.Active"), FString("Mission active"));
	GameplayTags.Mission_Status_Completed = Manager.AddNativeGameplayTag(FName("Mission.Status.Completed"), FString("Mission completed"));
	GameplayTags.Mission_Status_Failed = Manager.AddNativeGameplayTag(FName("Mission.Status.Failed"), FString("Mission failed"));

	// Faction Tags
	GameplayTags.Faction_Civilian = Manager.AddNativeGameplayTag(FName("Faction.Civilian"), FString("Unarmed Civilians"));
	GameplayTags.Faction_MarwarCartel = Manager.AddNativeGameplayTag(FName("Faction.MarwarCartel"), FString("Marwar Cartel Syndicate"));
	GameplayTags.Faction_TharSmugglers = Manager.AddNativeGameplayTag(FName("Faction.TharSmugglers"), FString("Thar Border Smugglers"));
	GameplayTags.Faction_Police = Manager.AddNativeGameplayTag(FName("Faction.Police"), FString("Rajasthan State Police"));
}
