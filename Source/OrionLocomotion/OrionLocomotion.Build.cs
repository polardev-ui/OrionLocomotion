using UnrealBuildTool;

public class OrionLocomotion : ModuleRules
{
    public OrionLocomotion(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "NetCore" });
        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
