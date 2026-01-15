#include "DynamicBoneImportLibrary.h"   // ✅ MUST be first

#include "DynamicBoneParamAsset.h"
#include "DynamicBoneBustParam.h"
#include "DynamicBoneParam.h"
#include "ItemPrefab.h"

#include "Logging/LogMacros.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "UObject/SoftObjectPath.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/Package.h"

#include "Misc/PackageName.h"

#include "DynamicBoneImporterSettings.h"


// ---------- JSON HELPERS ----------

static bool TryGetObj(const TSharedPtr<FJsonObject>& Parent, const TCHAR* Field, TSharedPtr<FJsonObject>& OutObj)
{
    if (!Parent.IsValid()) return false;
    const TSharedPtr<FJsonObject>* Ptr = nullptr;
    if (Parent->TryGetObjectField(Field, Ptr) && Ptr && Ptr->IsValid())
    {
        OutObj = *Ptr;
        return true;
    }
    return false;
}

static bool TryGetString(const TSharedPtr<FJsonObject>& Obj, const TCHAR* Field, FString& Out)
{
    return Obj.IsValid() && Obj->TryGetStringField(Field, Out);
}

static bool TryGetInt(const TSharedPtr<FJsonObject>& Obj, const TCHAR* Field, int32& Out)
{
    if (!Obj.IsValid() || !Obj->HasTypedField<EJson::Number>(Field)) return false;
    Out = (int32)Obj->GetNumberField(Field);
    return true;
}

static bool TryGetFloat(const TSharedPtr<FJsonObject>& Obj, const TCHAR* Field, float& Out)
{
    if (!Obj.IsValid() || !Obj->HasTypedField<EJson::Number>(Field)) return false;
    Out = (float)Obj->GetNumberField(Field);
    return true;
}

// ---------- OVERRIDES ----------

static void ApplyOverridesToParam(FDynamicBoneParam& P)
{
    const UDynamicBoneImporterSettings* S = GetDefault<UDynamicBoneImporterSettings>();
    if (!S || !S->bEnableOverrides)
    {
        return;
    }

    if (S->bOverrideAirResistance)            P.airResistance = S->AirResistance;
    if (S->bOverrideMinAngleLimitVertical)    P.MinAngleLimitVertical = S->MinAngleLimitVertical;
    if (S->bOverrideMaxAngleLimitVertical)    P.MaxAngleLimitVertical = S->MaxAngleLimitVertical;
    if (S->bOverrideMinAngleLimitHorizon)     P.MinAngleLimitHorizon = S->MinAngleLimitHorizon;
    if (S->bOverrideMaxAngleLimitHorizon)     P.MaxAngleLimitHorizon = S->MaxAngleLimitHorizon;

    if (S->bOverrideGoalStrength)             P.GoalStrength = S->GoalStrength;
    if (S->bOverrideGravityScale)             P.gravityScale = S->GravityScale;

    if (S->bOverrideFakeFrictionRateBust)     P.fakeFrictionRateBust = S->FakeFrictionRateBust;
    if (S->bOverrideGoalStrengthCoefBust)     P.goalStrengthCoefBust = S->GoalStrengthCoefBust;

    if (S->bOverrideHorizontalVelocityLimit)  P.horizontalVelocityLimit = S->HorizontalVelocityLimit;
    if (S->bOverrideHorizontalProneLimitMin)  P.horizontalProneLimitMin = S->HorizontalProneLimitMin;
    if (S->bOverrideHorizontalProneLimitMax)  P.horizontalProneLimitMax = S->HorizontalProneLimitMax;
    if (S->bOverrideVerticalProneLimitMin)    P.verticalProneLimitMin = S->VerticalProneLimitMin;
    if (S->bOverrideVerticalProneLimitMax)    P.verticalProneLimitMax = S->VerticalProneLimitMax;
}

static void ApplyOverridesToBust(FDynamicBoneBustParam& Bust)
{
    const UDynamicBoneImporterSettings* S = GetDefault<UDynamicBoneImporterSettings>();
    if (!S || !S->bEnableOverrides) return;

    ApplyOverridesToParam(Bust.L_Bust);
    ApplyOverridesToParam(Bust.R_Bust);

    if (S->bOverrideVerticalRotOffset)       Bust.verticalRotOffset    = S->VerticalRotOffset;
    if (S->bOverrideVerticalRotOffsetAdd)    Bust.verticalRotOffsetAdd = S->VerticalRotOffsetAdd;
    if (S->bOverrideHorizontalRotOffset)     Bust.horizontalRotOffset  = S->HorizontalRotOffset;
    if (S->bOverrideTurnBoostOffset)         Bust.turnBoostOffset      = S->TurnBoostOffset;
}

// ---------- PARSERS ----------

static void ParseDynamicBoneParam(const TSharedPtr<FJsonObject>& Src, FDynamicBoneParam& Dst)
{
    // Strings
    TryGetString(Src, TEXT("BoneName"), Dst.BoneName);

    // Floats (exact names match your struct + json)
    TryGetFloat(Src, TEXT("airResistance"), Dst.airResistance);
    TryGetFloat(Src, TEXT("MinAngleLimitVertical"), Dst.MinAngleLimitVertical);
    TryGetFloat(Src, TEXT("MaxAngleLimitVertical"), Dst.MaxAngleLimitVertical);
    TryGetFloat(Src, TEXT("MinAngleLimitHorizon"), Dst.MinAngleLimitHorizon);
    TryGetFloat(Src, TEXT("MaxAngleLimitHorizon"), Dst.MaxAngleLimitHorizon);
    TryGetFloat(Src, TEXT("GoalStrength"), Dst.GoalStrength);
    TryGetFloat(Src, TEXT("gravityScale"), Dst.gravityScale);
    TryGetFloat(Src, TEXT("fakeFrictionRateBust"), Dst.fakeFrictionRateBust);
    TryGetFloat(Src, TEXT("goalStrengthCoefBust"), Dst.goalStrengthCoefBust);
    TryGetFloat(Src, TEXT("horizontalVelocityLimit"), Dst.horizontalVelocityLimit);
    TryGetFloat(Src, TEXT("horizontalProneLimitMin"), Dst.horizontalProneLimitMin);
    TryGetFloat(Src, TEXT("horizontalProneLimitMax"), Dst.horizontalProneLimitMax);
    TryGetFloat(Src, TEXT("verticalProneLimitMin"), Dst.verticalProneLimitMin);
    TryGetFloat(Src, TEXT("verticalProneLimitMax"), Dst.verticalProneLimitMax);

    ApplyOverridesToParam(Dst);
}

static void ParseBustParamValue(const TSharedPtr<FJsonObject>& ValueObj, FDynamicBoneBustParam& Out)
{
    TryGetInt(ValueObj, TEXT("ID"), Out.ID);
    TryGetInt(ValueObj, TEXT("RefId"), Out.RefId);
    TryGetInt(ValueObj, TEXT("RVer"), Out.RVer);

    TryGetFloat(ValueObj, TEXT("verticalRotOffset"), Out.verticalRotOffset);
    TryGetFloat(ValueObj, TEXT("verticalRotOffsetAdd"), Out.verticalRotOffsetAdd);
    TryGetFloat(ValueObj, TEXT("horizontalRotOffset"), Out.horizontalRotOffset);
    TryGetFloat(ValueObj, TEXT("turnBoostOffset"), Out.turnBoostOffset);

    TSharedPtr<FJsonObject> LBustObj;
    if (TryGetObj(ValueObj, TEXT("L_Bust"), LBustObj))
    {
        ParseDynamicBoneParam(LBustObj, Out.L_Bust);
    }

    TSharedPtr<FJsonObject> RBustObj;
    if (TryGetObj(ValueObj, TEXT("R_Bust"), RBustObj))
    {
        ParseDynamicBoneParam(RBustObj, Out.R_Bust);
    }

    // ✅ Bust overrides LAST
    ApplyOverridesToBust(Out);
}

// Everything Else

static FString SanitizeAssetName(const FString& In)
{
    FString Out = In;
    Out.ReplaceInline(TEXT(" "), TEXT("_"));
    Out.ReplaceInline(TEXT("-"), TEXT("_"));
    Out.ReplaceInline(TEXT("."), TEXT("_"));
    Out.ReplaceInline(TEXT(":"), TEXT("_"));
    Out.ReplaceInline(TEXT("/"), TEXT("_"));
    Out.ReplaceInline(TEXT("\\"), TEXT("_"));
    return Out;
}

static UItemPrefab* EnsureItemPrefabExists(const FString& ObjectPath)
{
    // ObjectPath should look like:
    // "/Game/Character/Item/Item_Prefab/wkz/bdf/IP_wkz_bdf_1p.IP_wkz_bdf_1p"

    if (ObjectPath.IsEmpty())
    {
        return nullptr;
    }

    // If it already exists, load it and return it.
    if (UItemPrefab* Existing = LoadObject<UItemPrefab>(nullptr, *ObjectPath))
    {
        return Existing;
    }

    // Split "/Game/.../Name.Name" into:
    // PackagePath = "/Game/.../Name"
    // AssetName   = "Name"
    FString PackagePath;
    FString AssetName;

    if (!ObjectPath.Split(TEXT("."), &PackagePath, &AssetName))
    {
        // Not in expected "Package.Asset" format
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Invalid ItemPrefab object path: %s"), *ObjectPath);
        return nullptr;
    }

    // Create the package (folder+asset container)
    UPackage* Package = CreatePackage(*PackagePath);
    if (!Package)
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Failed to create package for ItemPrefab: %s"), *PackagePath);
        return nullptr;
    }

    // Create the UObject asset itself
    UItemPrefab* NewIP = NewObject<UItemPrefab>(
        Package,
        UItemPrefab::StaticClass(),
        *AssetName,
        RF_Public | RF_Standalone | RF_Transactional
    );

    if (!NewIP)
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Failed to create ItemPrefab: %s"), *ObjectPath);
        return nullptr;
    }

    // Make it show up in Content Browser and be saveable
    FAssetRegistryModule::AssetCreated(NewIP);
    NewIP->MarkPackageDirty();
    Package->MarkPackageDirty();

    UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: Created missing ItemPrefab: %s"), *ObjectPath);

    return NewIP;
}

void UDynamicBoneImportLibrary::TestImporter()
{
    UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: TestImporter() called successfully."));
}

void UDynamicBoneImportLibrary::ImportDynamicBoneParamAssetFromJson(const FString& JsonFile)
{
    UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: Import called with JsonFile='%s'"), *JsonFile);

    if (JsonFile.IsEmpty())
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: JsonFile path is empty."));
        return;
    }

    if (!FPaths::FileExists(JsonFile))
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: File does not exist: %s"), *JsonFile);
        return;
    }

    FString JsonText;
    if (!FFileHelper::LoadFileToString(JsonText, *JsonFile))
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Failed to read JSON file."));
        return;
    }

    TSharedPtr<FJsonValue> RootValue;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonText);

    if (!FJsonSerializer::Deserialize(Reader, RootValue) || !RootValue.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Failed to parse JSON."));
        return;
    }

    const TArray<TSharedPtr<FJsonValue>>* RootArray = nullptr;
    if (!RootValue->TryGetArray(RootArray))
    {
        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: JSON root is not an array."));
        return;
    }

    // Find the DynamicBoneParamAsset entry
    for (const TSharedPtr<FJsonValue>& Entry : *RootArray)
    {
        const TSharedPtr<FJsonObject>* Obj = nullptr;
        if (!Entry->TryGetObject(Obj) || !Obj || !Obj->IsValid())
        {
            continue;
        }

        FString Type;
        if (!(*Obj)->TryGetStringField(TEXT("Type"), Type))
        {
            continue;
        }

        if (Type == TEXT("DynamicBoneParamAsset"))
        {
            FString AssetName;
            if ((*Obj)->TryGetStringField(TEXT("Name"), AssetName))
            {
                const FString TargetFolder = TEXT("/Game/Character/Item/DynamicBone");
                const FString SafeName = SanitizeAssetName(AssetName);
                const FString PackagePath = TargetFolder / SafeName;
                const FString FullObjectPath = PackagePath + TEXT(".") + SafeName;


                UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: Target asset %s"), *FullObjectPath);

                // Try load existing first (so re-running the import updates instead of making a new object)
                UDynamicBoneParamAsset* TargetAsset = LoadObject<UDynamicBoneParamAsset>(nullptr, *FullObjectPath);
                UPackage* Package = nullptr;

                if (TargetAsset)
                {
                    UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: Asset exists, overwriting."));
                    TargetAsset->Modify();
                    Package = TargetAsset->GetOutermost();
                }
                else
                {
                    UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: Creating new asset."));

                    Package = CreatePackage(*PackagePath);
                    if (!Package)
                    {
                        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Failed to create package: %s"), *PackagePath);
                        return;
                    }
                    Package->FullyLoad();

                    TargetAsset = NewObject<UDynamicBoneParamAsset>(
                        Package,
                        UDynamicBoneParamAsset::StaticClass(),
                        *SafeName,
                        RF_Public | RF_Standalone | RF_Transactional
                    );

                    if (!TargetAsset)
                    {
                        UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Failed to create UDynamicBoneParamAsset object."));
                        return;
                    }

                    FAssetRegistryModule::AssetCreated(TargetAsset);
                }

                // --- Parse Properties.ItemBustParams and fill the map ---
                TSharedPtr<FJsonObject> PropertiesObj;
                if (!TryGetObj(*Obj, TEXT("Properties"), PropertiesObj))
                {
                    UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Missing 'Properties' object."));
                    return;
                }

                const TArray<TSharedPtr<FJsonValue>>* ItemBustParamsArray = nullptr;
                if (!PropertiesObj->TryGetArrayField(TEXT("ItemBustParams"), ItemBustParamsArray) || !ItemBustParamsArray)
                {
                    UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Missing Properties.ItemBustParams array."));
                    return;
                }

                TargetAsset->ItemBustParams.Empty();

                int32 ImportedCount = 0;

                for (const TSharedPtr<FJsonValue>& PairVal : *ItemBustParamsArray)
                {
                    const TSharedPtr<FJsonObject>* PairObjPtr = nullptr;
                    if (!PairVal.IsValid() || !PairVal->TryGetObject(PairObjPtr) || !PairObjPtr || !PairObjPtr->IsValid())
                    {
                        continue;
                    }

                    FString KeyString;
                    (*PairObjPtr)->TryGetStringField(TEXT("Key"), KeyString);

                    TSharedPtr<FJsonObject> ValueObj;
                    if (!TryGetObj(*PairObjPtr, TEXT("Value"), ValueObj))
                    {
                        continue;
                    }

                    FDynamicBoneBustParam BustParam;
                    ParseBustParamValue(ValueObj, BustParam);

                    TSoftObjectPtr<UItemPrefab> KeySoft;

                    if (!KeyString.IsEmpty())
                    {
                        // Ensure the referenced ItemPrefab exists as an actual asset in your project
                        EnsureItemPrefabExists(KeyString);

                        // Store the soft reference key
                        KeySoft = TSoftObjectPtr<UItemPrefab>(FSoftObjectPath(KeyString));
                    }

                    TargetAsset->ItemBustParams.Add(KeySoft, BustParam);

                    ImportedCount++;
                }

                TargetAsset->MarkPackageDirty();
                if (Package) { Package->MarkPackageDirty(); }

                UE_LOG(LogTemp, Warning, TEXT("DynamicBoneImporter: Imported %d ItemBustParams entries."), ImportedCount);



            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: Asset entry has no 'Name' field."));
            }

            return; // Stop after first match
        }
    }

    UE_LOG(LogTemp, Error, TEXT("DynamicBoneImporter: No DynamicBoneParamAsset entry found in JSON."));
}


