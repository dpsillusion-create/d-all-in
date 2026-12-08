// ARKFALL - Runtime module
using UnrealBuildTool;

public class ARKFALL : ModuleRules
{
	public ARKFALL(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.Add(ModuleDirectory);

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "NetCore", "GameplayTags"
		});
	}
}
