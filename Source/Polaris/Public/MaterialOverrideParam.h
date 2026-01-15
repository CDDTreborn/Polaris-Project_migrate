#pragma once
#include "CoreMinimal.h"
#include "EMaterialOverrideType.h"
#include "ItemPositionKey.h"
#include "MaterialOverrideParam.generated.h"

class UMaterialInterface;

USTRUCT(BlueprintType)
struct POLARIS_API FMaterialOverrideParam {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    EMaterialOverrideType OverrideType;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    FItemPositionKey TgtPosition;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    FName TgtMaterialSlotName;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TSoftObjectPtr<UMaterialInterface> OverrideMaterial;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    FString ResourceTag;
    
    FMaterialOverrideParam();
};

