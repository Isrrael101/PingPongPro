using UnrealBuildTool;
using System.Collections.Generic;

public class PingPongProTarget : TargetRules
{
	public PingPongProTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		bOverrideBuildEnvironment = true;
		ExtraModuleNames.Add("PingPongPro");
	}
}
