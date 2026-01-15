#pragma once
#include "CoreMinimal.h"
#include "EDebugCaptureItemFilterExecution.generated.h"

UENUM(BlueprintType)
enum class EDebugCaptureItemFilterExecution : uint8 {
    None,
    Remove,
    Replace,
};

