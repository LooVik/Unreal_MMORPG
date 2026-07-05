using UnrealBuildTool;
using System.Collections.Generic;

public class Unreal_MMORPGTarget : TargetRules
{
	public Unreal_MMORPGTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Unreal_MMORPG");
	}
}
