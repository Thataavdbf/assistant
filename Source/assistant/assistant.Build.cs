// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class assistant : ModuleRules
{
	public assistant(ReadOnlyTargetRules Target) : base(Target)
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
			"GameplayTags",
			"GameplayTasks",
			"NetCore",
			"GameplayAbilities"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"assistant",
			"assistant/Variant_Platforming",
			"assistant/Variant_Platforming/Animation",
			"assistant/Variant_Combat",
			"assistant/Variant_Combat/AI",
			"assistant/Variant_Combat/Animation",
			"assistant/Variant_Combat/Gameplay",
			"assistant/Variant_Combat/Interfaces",
			"assistant/Variant_Combat/UI",
			"assistant/Variant_SideScrolling",
			"assistant/Variant_SideScrolling/AI",
			"assistant/Variant_SideScrolling/Gameplay",
			"assistant/Variant_SideScrolling/Interfaces",
			"assistant/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
