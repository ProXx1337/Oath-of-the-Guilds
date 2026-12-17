using UnrealBuildTool;
public class OathOfTheGuilds : ModuleRules
{
    public OathOfTheGuilds(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore", "GameplayAbilities",
            "GameplayTags", "GameplayTasks", "AIModule", "NavigationSystem"
        });
    }
}
