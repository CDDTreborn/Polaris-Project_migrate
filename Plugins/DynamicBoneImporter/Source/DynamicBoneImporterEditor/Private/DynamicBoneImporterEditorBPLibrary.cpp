#include "DynamicBoneImporterEditorBPLibrary.h"

#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#include "Logging/LogMacros.h"
#include "IPythonScriptPlugin.h"

void UDynamicBoneImporterEditorBPLibrary::RunBatchImportPython()
{
    TSharedPtr<IPlugin> Plugin =
        IPluginManager::Get().FindPlugin(TEXT("DynamicBoneImporter"));

    if (!Plugin.IsValid())
    {
        UE_LOG(LogTemp, Error,
            TEXT("DynamicBoneImporter: Could not find plugin 'DynamicBoneImporter'."));
        return;
    }

    const FString ScriptPath = FPaths::Combine(
        Plugin->GetBaseDir(),
        TEXT("Content"),
        TEXT("Python"),
        TEXT("BatchImportDynamicBones.py")
    );

    if (!FPaths::FileExists(ScriptPath))
    {
        UE_LOG(LogTemp, Error,
            TEXT("DynamicBoneImporter: Python script not found: %s"), *ScriptPath);
        return;
    }

    FString Cmd = FString::Printf(
        TEXT("exec(compile(open(r\"%s\", \"r\", encoding=\"utf-8\").read(), r\"%s\", \"exec\"), globals(), globals())"),
        *ScriptPath,
        *ScriptPath
    );

    UE_LOG(LogTemp, Warning,
        TEXT("DynamicBoneImporter: Running Python script: %s"), *ScriptPath);

    IPythonScriptPlugin::Get()->ExecPythonCommand(*Cmd);
}
