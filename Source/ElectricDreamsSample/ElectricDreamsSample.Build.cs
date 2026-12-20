// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ElectricDreamsSample : ModuleRules
{
	public ElectricDreamsSample(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore",
			"GameplayAbilities",
			"ContextualAnimation",
			"GameplayTags",
			"GameplayTasks",
			"GameplayBehaviorsModule",
			"DeveloperSettings"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {
			"RHI",
			"AudioModulation"
		});

		

	}
}
