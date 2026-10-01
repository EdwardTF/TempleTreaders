// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TempleTreaders : ModuleRules
{
	public TempleTreaders(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"OnlineSubsystem",
			"OnlineSubsystemUtils",
			"OnlineSubsystemEOS"

		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"TempleTreaders",
			"TempleTreaders/Variant_Horror",
			"TempleTreaders/Variant_Horror/UI",
			"TempleTreaders/Variant_Shooter",
			"TempleTreaders/Variant_Shooter/AI",
			"TempleTreaders/Variant_Shooter/UI",
			"TempleTreaders/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
