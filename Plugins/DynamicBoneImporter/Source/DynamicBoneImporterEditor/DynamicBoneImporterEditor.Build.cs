using UnrealBuildTool;

public class DynamicBoneImporterEditor : ModuleRules
{
    public DynamicBoneImporterEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "Slate",
            "SlateCore",
            "DynamicBoneImporter", // <-- depends on runtime module
            "Polaris",
            "PolarisEditor"
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "DeveloperSettings",
            "UnrealEd",
            "ToolMenus",
            "Projects",
            "PythonScriptPlugin",
            "PythonScriptPluginPreload",
            "AssetRegistry",
            "AssetTools",
            "Json",
            "JsonUtilities"
        });
    }
}
