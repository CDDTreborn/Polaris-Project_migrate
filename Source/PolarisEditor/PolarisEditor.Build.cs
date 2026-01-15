using UnrealBuildTool;

    public class PolarisEditor: ModuleRules
    {
         public PolarisEditor(ReadOnlyTargetRules Target) : base(Target)
         {
               PublicIncludePaths.AddRange(new string[]
                  {
                  "PolarisEditor/Public"
                  });
               
               PrivateDependencyModuleNames.AddRange(new string[] 
                  {
                  "Core", 
                  "CoreUObject", 
                  "Engine", 
                  "Polaris", 
                  "Slate", 
                  "SlateCore"
                  });
         }
    }


   