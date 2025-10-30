// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MyProject1 : ModuleRules
{
	public MyProject1(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", 
            "InputCore", "HeadMountedDisplay", "EnhancedInput"
            ,"AIModule","GameplayTasks","NavigationSystem","UMG","Slate","SlateCore",
            "HTTP","Json","JsonUtilities"});

        // 移除不存在的目录引用
        PublicIncludePaths.AddRange(
            new string[]
        {
            "MyProject1"
        });

    }
}
