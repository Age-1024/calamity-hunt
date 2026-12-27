import unreal
import os
files = []
for root, dirs, names in os.walk(r'D:/myGame/RawImport/Environment'):
    for n in names:
        if n.endswith(('.obj','.glb','.gltf','.fbx')) and ('KayKitCity' in n or 'KayKitHex' in n):
            files.append(os.path.join(root, n))
for root, dirs, names in os.walk(r'D:/myGame/RawImport/Props'):
    for n in names:
        if n.endswith(('.obj','.glb','.gltf','.fbx')) and 'KayKitCity' in n:
            files.append(os.path.join(root, n))
unreal.log('IMPORT_CANDIDATES {}'.format(len(files)))
for abs_path in files:
    name = os.path.splitext(os.path.basename(abs_path))[0]
    if 'Props' in abs_path.replace('\\','/'):
        dest = '/Game/Imported/Props'
    else:
        dest = '/Game/Imported/Environment'
    if not unreal.EditorAssetLibrary.does_directory_exist(dest):
        unreal.EditorAssetLibrary.make_directory(dest)
    task = unreal.AssetImportTask()
    task.filename = abs_path
    task.destination_path = dest
    task.destination_name = name
    task.automated = True
    task.replace_existing = True
    task.save = True
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    unreal.log('Imported {} -> {}'.format(abs_path, list(task.imported_object_paths) if task.imported_object_paths else []))
unreal.EditorAssetLibrary.save_directory('/Game/Imported', only_if_is_dirty=False, recursive=True)
unreal.log('IMPORT_NEW_DONE')
