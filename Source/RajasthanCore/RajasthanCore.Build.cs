// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RajasthanCore : ModuleRules
{
	public RajasthanCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTags",
			"UMG",
			"Slate",
			"SlateCore",
			"ChaosVehicles",
			"PhysicsCore",
			"AIModule",
			"NavigationSystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {
			"DeveloperSettings",
			"RenderCore",
			"RHI"
		});

		// Public include directories
		PublicIncludePaths.AddRange(new string[] {
			ModuleDirectory
		});
	}
}
