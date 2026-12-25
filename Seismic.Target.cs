using UnrealBuildTool;

public class SeismicTarget : TargetRules
{
	public SeismicTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		
		ExtraModuleNames.AddRange( new string[] { "SeismicCore" } );
	}
}
