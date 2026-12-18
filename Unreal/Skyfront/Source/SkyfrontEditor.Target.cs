using UnrealBuildTool;

public class SkyfrontEditorTarget : TargetRules
{
    public SkyfrontEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("Skyfront");
    }
}
