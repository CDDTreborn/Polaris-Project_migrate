import unreal
import os


def get_settings():
    # Most reliable: load the UCLASS by script path
    cls = unreal.load_class(None, "/Script/DynamicBoneImporter.DynamicBoneImporterSettings")
    if cls:
        return unreal.get_default_object(cls)

    # Fallbacks (sometimes module/name differs depending on how it compiled)
    candidates = [
        "/Script/DynamicBoneImporter.UDynamicBoneImporterSettings",
        "/Script/DynamicBoneImporter.DynamicBoneImporterSettings_C",
        "/Script/DynamicBoneImporterEditor.DynamicBoneImporterSettings",
        "/Script/DynamicBoneImporterEditor.UDynamicBoneImporterSettings",
    ]

    for path in candidates:
        cls = unreal.load_class(None, path)
        if cls:
            return unreal.get_default_object(cls)

    raise RuntimeError(
        "Could not load UDynamicBoneImporterSettings. "
        "Tried /Script/DynamicBoneImporter.DynamicBoneImporterSettings and fallbacks."
    )

def resolve_batch_folder(settings):
    # Use C++ property name to avoid python naming differences
    dir_path = settings.get_editor_property("BatchFolder")  # FDirectoryPath
    rel = dir_path.path if dir_path else ""
    if not rel:
        raise RuntimeError("Batch Folder is empty in Project Settings > Plugins > Dynamic Bone Importer.")

    # If stored relative to Content, make it absolute
    if not os.path.isabs(rel):
        rel = os.path.join(unreal.Paths.project_content_dir(), rel)

    return os.path.normpath(rel)


def main():
    settings = get_settings()

    folder = resolve_batch_folder(settings)

    recurse = bool(settings.get_editor_property("bRecurseSubfolders"))
    name_filter = (settings.get_editor_property("FilenameContainsFilter") or "").lower()

    unreal.log_warning(f"[DynamicBoneImporter] Batch folder: {folder}")
    if not os.path.isdir(folder):
        raise RuntimeError(f"Batch folder does not exist on disk: {folder}")

    files = []
    if recurse:
        for root, _, fnames in os.walk(folder):
            for f in fnames:
                if not f.lower().endswith(".json"):
                    continue
                if name_filter and name_filter not in f.lower():
                    continue
                files.append(os.path.join(root, f))
    else:
        for f in os.listdir(folder):
            if not f.lower().endswith(".json"):
                continue
            if name_filter and name_filter not in f.lower():
                continue
            files.append(os.path.join(folder, f))

    files.sort()
    unreal.log_warning(f"[DynamicBoneImporter] Found {len(files)} json file(s). Importing...")

    for path in files:
        unreal.log_warning(f"[DynamicBoneImporter] Importing: {path}")
        unreal.DynamicBoneImportLibrary.import_dynamic_bone_param_asset_from_json(path)

    unreal.log_warning("[DynamicBoneImporter] Batch import complete.")


    for path in files:
        unreal.log_warning(f"[DynamicBoneImporter] Importing: {path}")
        unreal.DynamicBoneImportLibrary.import_dynamic_bone_param_asset_from_json(path)

    unreal.log_warning("[DynamicBoneImporter] Batch import complete.")

if __name__ == "__main__":
    main()
