using UnrealBuildTool;
using System.Collections.Generic;

public class PingPongProEditorTarget : TargetRules
{
	public PingPongProEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		bOverrideBuildEnvironment = true;
		ExtraModuleNames.Add("PingPongPro");
	}
}
