// ARKFALL - Game target
using UnrealBuildTool;
using System.Collections.Generic;

public class ARKFALLTarget : TargetRules
{
	public ARKFALLTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ARKFALL");
	}
}
