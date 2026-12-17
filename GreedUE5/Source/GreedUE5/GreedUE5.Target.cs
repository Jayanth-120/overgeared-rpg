using UnrealBuildTool;
using System.Collections.Generic;

public class GreedUE5Target : TargetRules
{
    public GreedUE5Target(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("GreedUE5");
    }
}
