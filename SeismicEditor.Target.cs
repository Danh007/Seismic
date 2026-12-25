using UnrealBuildTool;

public class SeismicEditorTarget : TargetRules
{
	public SeismicEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		
		ExtraModuleNames.AddRange( new string[] { "SeismicCore" } );
	}
}