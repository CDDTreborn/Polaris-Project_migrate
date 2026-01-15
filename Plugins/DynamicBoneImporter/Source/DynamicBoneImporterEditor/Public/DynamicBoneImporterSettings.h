#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Misc/Paths.h"
#include "UObject/SoftObjectPath.h"
#include "DynamicBoneImporterSettings.generated.h"

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Dynamic Bone Importer"))
class DYNAMICBONEIMPORTEREDITOR_API UDynamicBoneImporterSettings : public UDeveloperSettings
{
    GENERATED_BODY()

public:
    // Where this appears in Project Settings
    virtual FName GetCategoryName() const override { return TEXT("Plugins"); }

    // Master toggle (optional but nice)
    UPROPERTY(EditAnywhere, Config, Category="Overrides")
    bool bEnableOverrides = true;

    // ---- Overrides for FDynamicBoneParam (applies to BOTH L_Bust and R_Bust) ----

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideAirResistance = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideAirResistance"))
    float AirResistance = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideMinAngleLimitVertical = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideMinAngleLimitVertical"))
    float MinAngleLimitVertical = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideMaxAngleLimitVertical = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideMaxAngleLimitVertical"))
    float MaxAngleLimitVertical = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideMinAngleLimitHorizon = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideMinAngleLimitHorizon"))
    float MinAngleLimitHorizon = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideMaxAngleLimitHorizon = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideMaxAngleLimitHorizon"))
    float MaxAngleLimitHorizon = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideGoalStrength = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideGoalStrength"))
    float GoalStrength = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideGravityScale = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideGravityScale"))
    float GravityScale = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideFakeFrictionRateBust = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideFakeFrictionRateBust"))
    float FakeFrictionRateBust = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideGoalStrengthCoefBust = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideGoalStrengthCoefBust"))
    float GoalStrengthCoefBust = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideHorizontalVelocityLimit = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideHorizontalVelocityLimit"))
    float HorizontalVelocityLimit = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideHorizontalProneLimitMin = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideHorizontalProneLimitMin"))
    float HorizontalProneLimitMin = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideHorizontalProneLimitMax = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideHorizontalProneLimitMax"))
    float HorizontalProneLimitMax = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideVerticalProneLimitMin = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideVerticalProneLimitMin"))
    float VerticalProneLimitMin = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam")
    bool bOverrideVerticalProneLimitMax = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|DynamicBoneParam", meta=(EditCondition="bOverrideVerticalProneLimitMax"))
    float VerticalProneLimitMax = 0.0f;

    // ---- Overrides for FDynamicBoneBustParam (bust-level floats) ----

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust")
    bool bOverrideVerticalRotOffset = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust", meta=(EditCondition="bOverrideVerticalRotOffset"))
    float VerticalRotOffset = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust")
    bool bOverrideVerticalRotOffsetAdd = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust", meta=(EditCondition="bOverrideVerticalRotOffsetAdd"))
    float VerticalRotOffsetAdd = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust")
    bool bOverrideHorizontalRotOffset = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust", meta=(EditCondition="bOverrideHorizontalRotOffset"))
    float HorizontalRotOffset = 0.0f;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust")
    bool bOverrideTurnBoostOffset = false;

    UPROPERTY(EditAnywhere, Config, Category="Overrides|Bust", meta=(EditCondition="bOverrideTurnBoostOffset"))
    float TurnBoostOffset = 0.0f;

    // Folder on disk containing JSON files to import
    UPROPERTY(EditAnywhere, Config, Category="Batch Import", meta=(DisplayName="Batch Folder", RelativeToGameContentDir))
    FDirectoryPath BatchFolder;

    // If true, recurse through subfolders
    UPROPERTY(EditAnywhere, Config, Category="Batch Import")
    bool bRecurseSubfolders = true;

    // Optional: only import files containing this text
    UPROPERTY(EditAnywhere, Config, Category="Batch Import")
    FString FilenameContainsFilter;


};
