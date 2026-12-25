using UnrealBuildTool;
using System.Collections.Generic;

public class GuerreroDeMundosEditorTarget : TargetRules
{
    public GuerreroDeMundosEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("GuerreroDeMundos");
    }
}
