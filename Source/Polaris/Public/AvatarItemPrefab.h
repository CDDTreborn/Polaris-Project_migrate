#pragma once
#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "AvararItemPrefabReplaceData.h"
#include "AvararItemStaticMeshData.h"
#include "AvatarItemPrefabColorData.h"
#include "AvatarItemPrefab.generated.h"

class UMaterialInstance;
class USkeletalMesh;
class UStaticMesh;

UCLASS(Blueprintable)
class POLARIS_API UAvatarItemPrefab : public UObject {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    USkeletalMesh* SkeletalMesh;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    UStaticMesh* StaticMesh;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TArray<FAvararItemStaticMeshData> staticMeshDatas;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TArray<UMaterialInstance*> OverrideMaterials;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TArray<FAvararItemPrefabReplaceData> replaceDatas;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    bool autoReplaceForHead;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    bool autoReplaceForBeard;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(AllowPrivateAccess=true))
    TArray<FAvatarItemPrefabColorData> colorDatas;
    
    UAvatarItemPrefab();

    UFUNCTION(BlueprintCallable, BlueprintPure)
    bool CanOverride() const;
    
};

