#pragma once
#include "CoreMinimal.h"
#include "BodyRegionMeshMap.generated.h"

class UMeshComponent;

USTRUCT(BlueprintType)
struct POLARIS_API FBodyRegionMeshMap {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Instanced, meta=(AllowPrivateAccess=true))
    TArray<UMeshComponent*> MeshComponent;
    
    FBodyRegionMeshMap();
};

