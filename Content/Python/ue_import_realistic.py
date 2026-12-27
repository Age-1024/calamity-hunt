import unreal
import os
RAW_DIRS = [
    r"D:/myGame/RawImport/Environment/RealisticHorror",
    r"D:/myGame/RawImport/Props/RealisticHorror",
    r"D:/myGame/RawImport/Creatures/RealisticHorror",
]
DEST_ROOT = "/Game/Imported"

def ensure_dir(content_path):
    if not unreal.EditorAssetLibrary.does_directory_exist(content_path):
        unreal.EditorAssetLibrary.make_directory(content_path)

def import_file(abs_path, dest_path):
    ensure_dir(dest_path)
    task = unreal.AssetImportTask()
    task.filename = abs_path
    task.destination_path = dest_path
    task.automated = True
    task.replace_existing = True
    task.save = True
    ext = os.path.splitext(abs_path)[1].lower()
    if ext == ".fbx":
        options = unreal.FbxImportUI()
        options.set_editor_property("import_mesh", True)
        options.set_editor_property("import_as_skeletal", False)
        options.set_editor_property("import_materials", True)
        options.set_editor_property("import_textures", True)
        sm = options.static_mesh_import_data
        sm.set_editor_property("combine_meshes", True)
        sm.set_editor_property("auto_generate_collision", True)
        task.options = options
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    imported = list(task.imported_object_paths) if task.imported_object_paths else []
    unreal.log("Imported {} -> {} :: {}".format(abs_path, dest_path, imported))
    return imported

def main():
    count = 0
    for raw in RAW_DIRS:
        if not os.path.isdir(raw):
            unreal.log_warning("missing " + raw)
            continue
        for root, _dirs, files in os.walk(raw):
            for name in files:
                ext = os.path.splitext(name)[1].lower()
                if ext not in [".fbx", ".glb", ".gltf", ".obj"]:
                    continue
                if "textures" in root.replace("\\", "/").lower():
                    continue
                abs_path = os.path.join(root, name)
                rel = os.path.relpath(root, r"D:/myGame/RawImport")
                rel = "/".join(rel.split(os.sep))
                dest = DEST_ROOT + "/" + rel
                try:
                    import_file(abs_path, dest)
                    count += 1
                except Exception as exc:
                    unreal.log_error("FAIL {} : {}".format(abs_path, exc))
    unreal.EditorAssetLibrary.save_directory(DEST_ROOT, only_if_is_dirty=False, recursive=True)
    unreal.log("IMPORT_DONE count={}".format(count))

if __name__ == "__main__":
    main()
