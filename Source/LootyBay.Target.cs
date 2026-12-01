using UnrealBuildTool;
using System.Collections.Generic;

public class LootyBayTarget : TargetRules
{
    public LootyBayTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("LootyBay");
    }
}