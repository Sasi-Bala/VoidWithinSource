// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class VoidWithin : ModuleRules
{
	public VoidWithin(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" ,"Niagara","NiagaraCore",
			"AIModule" ,"MotionWarping","NavigationSystem","GameplayTasks","MetaHumanCore","AnimGraphRuntime","CableComponent","UMG"});
	}
}
