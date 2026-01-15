#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "DynamicBoneImporterEditorBPLibrary.generated.h"

UCLASS()
class DYNAMICBONEIMPORTEREDITOR_API UDynamicBoneImporterEditorBPLibrary
    : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(CallInEditor, BlueprintCallable, Category="Dynamic Bone Importer")
    static void RunBatchImportPython();
};
