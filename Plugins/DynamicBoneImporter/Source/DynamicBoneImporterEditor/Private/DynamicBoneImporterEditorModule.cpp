#include "DynamicBoneImporterEditorModule.h"

#include "ToolMenus.h"

#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#include "Logging/LogMacros.h"
#include "IPythonScriptPlugin.h"

#define LOCTEXT_NAMESPACE "FDynamicBoneImporterEditorModule"

void FDynamicBoneImporterEditorModule::StartupModule()
{
    UToolMenus::RegisterStartupCallback(
        FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FDynamicBoneImporterEditorModule::RegisterMenus)
    );
}

void FDynamicBoneImporterEditorModule::ShutdownModule()
{
    UToolMenus::UnRegisterStartupCallback(this);
    UToolMenus::UnregisterOwner(this);
}

void FDynamicBoneImporterEditorModule::RegisterMenus()
{
    UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Tools");
    if (!Menu) return;

    FToolMenuSection& Section = Menu->FindOrAddSection("DynamicBoneImporter");

    Section.AddMenuEntry(
        "DynamicBoneImporter_RunBatchImport",
        LOCTEXT("RunBatchImport_Label", "Dynamic Bone: Batch Import (Python)"),
        LOCTEXT("RunBatchImport_Tooltip", "Runs the BatchImportDynamicBones.py script from the plugin Content/Python folder."),
        FSlateIcon(),
        FUIAction(FExecuteAction::CreateRaw(this, &FDynamicBoneImporterEditorModule::RunBatchImportPython))
    );
}

void FDynamicBoneImporterEditorModule::RunBatchImportPython()
{
    TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("DynamicBoneImporter"));
    if (!Plugin.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Could not find plugin 'DynamicBoneImporter'."));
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
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Python script not found: %s"), *ScriptPath);
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: Running Python script: %s"), *ScriptPath);

    // Works reliably in UE Python
    const FString Cmd = FString::Printf(
        TEXT("exec(compile(open(r\"%s\", \"r\", encoding=\"utf-8\").read(), r\"%s\", \"exec\"), globals(), globals())"),
        *ScriptPath,
        *ScriptPath
    );

    IPythonScriptPlugin::Get()->ExecPythonCommand(*Cmd);
}


#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FDynamicBoneImporterEditorModule, DynamicBoneImporterEditor)
