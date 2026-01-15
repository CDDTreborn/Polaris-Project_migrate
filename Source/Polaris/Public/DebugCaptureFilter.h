#pragma once
#include "CoreMinimal.h"
#include "EDebugCaptureCategory.h"
#include "EDebugCaptureItemFilterExecution.h"
#include "DebugCaptureFilter.generated.h"

class UItemPrefab;

USTRUCT(BlueprintType)
struct FDebugCaptureFilter {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    uint8 Timing;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    EDebugCaptureCategory SourceCategory;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    EDebugCaptureItemFilterExecution Execution;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TSoftObjectPtr<UItemPrefab> ReplaceItem;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TArray<TSoftObjectPtr<UItemPrefab>> ReplaceItems;
    
    POLARIS_API FDebugCaptureFilter();
};

