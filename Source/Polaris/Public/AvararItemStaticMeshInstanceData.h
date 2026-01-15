#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h" 
#include "AvararItemStaticMeshInstanceData.generated.h"

USTRUCT(BlueprintType)
struct POLARIS_API FAvararItemStaticMeshInstanceData {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    FTransform Transform;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    float animationStartSec;
    
    FAvararItemStaticMeshInstanceData();
};

