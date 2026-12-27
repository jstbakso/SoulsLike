using UnrealBuildTool;

public class SoulLike : ModuleRules
{
	public SoulLike(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "AIModule", "UMG", "CascadeRuntime"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate", "SlateCore", "Niagara", "AnimGraphRuntime", "GameplayTasks"
		});

		PublicIncludePaths.Add(ModuleDirectory);
	}
}
