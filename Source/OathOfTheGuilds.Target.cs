using UnrealBuildTool;
public class OathOfTheGuildsTarget : TargetRules
{
    public OathOfTheGuildsTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("OathOfTheGuilds");
    }
}
