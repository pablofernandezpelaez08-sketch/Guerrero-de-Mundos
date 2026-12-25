using UnrealBuildTool;
using System.Collections.Generic;

public class GuerreroDeMundosTarget : TargetRules
{
    public GuerreroDeMundosTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("GuerreroDeMundos");
    }
}
