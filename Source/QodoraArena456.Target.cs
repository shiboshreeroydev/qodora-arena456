using UnrealBuildTool;
using System.Collections.Generic;

public class QodoraArena456Target : TargetRules
{
	public QodoraArena456Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.AddRange(new string[] { "QodoraArena456" });
	}
}
