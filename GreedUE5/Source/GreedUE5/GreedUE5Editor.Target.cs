using UnrealBuildTool;
using System.Collections.Generic;

public class GreedUE5EditorTarget : TargetRules
{
    public GreedUE5EditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("GreedUE5");
    }
}
