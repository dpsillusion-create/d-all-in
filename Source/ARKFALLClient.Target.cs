// ARKFALL - Client target
using UnrealBuildTool;
using System.Collections.Generic;

public class ARKFALLClientTarget : TargetRules
{
	public ARKFALLClientTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Client;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ARKFALL");
	}
}
