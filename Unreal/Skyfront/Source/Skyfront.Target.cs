using UnrealBuildTool;

public class SkyfrontTarget : TargetRules
{
    public SkyfrontTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("Skyfront");
    }
}
