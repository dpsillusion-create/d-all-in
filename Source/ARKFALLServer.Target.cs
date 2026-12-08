// ARKFALL - Server target
using UnrealBuildTool;
using System.Collections.Generic;

public class ARKFALLServerTarget : TargetRules
{
	public ARKFALLServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ARKFALL");
	}
}
