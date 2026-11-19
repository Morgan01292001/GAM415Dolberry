// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GAM415dolberry : ModuleRules
{
	public GAM415dolberry(ReadOnlyTargetRules Target) : base(Target)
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
            "Niagara",
			"ProceduralMeshComponent"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"GAM415dolberry",
			"GAM415dolberry/Variant_Horror",
			"GAM415dolberry/Variant_Horror/UI",
			"GAM415dolberry/Variant_Shooter",
			"GAM415dolberry/Variant_Shooter/AI",
			"GAM415dolberry/Variant_Shooter/UI",
			"GAM415dolberry/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
