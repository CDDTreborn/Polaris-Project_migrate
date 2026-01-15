#pragma once
#include "CoreMinimal.h"
#include "AvararItemPrefabReplaceData.generated.h"

USTRUCT(BlueprintType)
struct POLARIS_API FAvararItemPrefabReplaceData {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    FString prefabIdentifier;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TArray<FString> targetMeshGroupNames;
    
    FAvararItemPrefabReplaceData();
};

