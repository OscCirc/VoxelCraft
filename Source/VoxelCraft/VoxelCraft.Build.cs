// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class VoxelCraft : ModuleRules
{
	public VoxelCraft(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[]{
			"ProceduralMeshComponent"
		});

		PublicIncludePaths.AddRange(new string[] {
			"VoxelCraft",
			"VoxelCraft/Variant_Horror",
			"VoxelCraft/Variant_Horror/UI",
			"VoxelCraft/Variant_Shooter",
			"VoxelCraft/Variant_Shooter/AI",
			"VoxelCraft/Variant_Shooter/UI",
			"VoxelCraft/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
