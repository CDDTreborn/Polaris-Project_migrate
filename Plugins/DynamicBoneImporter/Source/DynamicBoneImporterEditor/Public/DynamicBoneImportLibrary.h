#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "DynamicBoneImportLibrary.generated.h"

UCLASS()
class UDynamicBoneImportLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="DynamicBone|Import")
    static void TestImporter();

    UFUNCTION(BlueprintCallable, Category="DynamicBone|Import")
    static void ImportDynamicBoneParamAssetFromJson(const FString& JsonFile);
};
