#pragma once
#include "CoreMinimal.h"
#include "EAvataColorPaletteType.h"
#include "EAvatarColorType.h"
#include "EAvatarMaterialParameterType.h"
#include "EAvatarPartType.h"
#include "AvatarItemPrefabColorData.generated.h"

USTRUCT(BlueprintType)
struct POLARIS_API FAvatarItemPrefabColorData {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    EAvatarColorType colorType;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    EAvatarMaterialParameterType materialParameterType;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    EAvataColorPaletteType colorPaletteType;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    bool specifyFocusPartType;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    EAvatarPartType focusPartType;
    
    FAvatarItemPrefabColorData();
};

