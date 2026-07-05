using UnrealBuildTool;
using System.Collections.Generic;

public class Unreal_MMORPGEditorTarget : TargetRules
{
	public Unreal_MMORPGEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Unreal_MMORPG");
	}
}
