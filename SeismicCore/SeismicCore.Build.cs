using UnrealBuildTool;

public class SeismicCore : ModuleRules
{
	public SeismicCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		IWYUSupport = IWYUSupport.Full;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", 
															"CoreUObject", 
															"Engine", 
															"GameplayAbilities", 
															"GameplayTags", 
															"GameplayTasks",
															"EnhancedInput",   
    														"GameplayTags",
    														"TargetingSystem",
    														"UMG",
    														"AnimGraphRuntime",    });
		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
