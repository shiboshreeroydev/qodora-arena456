using UnrealBuildTool;
using System.Collections.Generic;

public class QodoraArena456EditorTarget : TargetRules
{
	public QodoraArena456EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.AddRange(new string[] { "QodoraArena456" });
	}
}
