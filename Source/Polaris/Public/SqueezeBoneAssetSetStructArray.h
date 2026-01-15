#pragma once
#include "CoreMinimal.h"
#include "SqueezeBoneAssetSetStruct.h"
#include "SqueezeBoneAssetSetStructArray.generated.h"

USTRUCT(BlueprintType)
struct POLARIS_API FSqueezeBoneAssetSetStructArray {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TArray<FSqueezeBoneAssetSetStruct> V;
    
    FSqueezeBoneAssetSetStructArray();
};

