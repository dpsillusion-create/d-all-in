// ARKFALL - Editor target
using UnrealBuildTool;
using System.Collections.Generic;

public class ARKFALLEditorTarget : TargetRules
{
	public ARKFALLEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ARKFALL");
	}
}
