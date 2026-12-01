using UnrealBuildTool;
using System.Collections.Generic;

public class LootyBayEditorTarget : TargetRules
{
    public LootyBayEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        BuildEnvironment = TargetBuildEnvironment.Unique;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("LootyBay");
    }
}