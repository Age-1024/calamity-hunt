import unreal
import os

def ensure_tex(path, dest_dir, name):
    if unreal.EditorAssetLibrary.does_asset_exist(dest_dir + '/' + name):
        return dest_dir + '/' + name
    task = unreal.AssetImportTask()
    task.filename = path
    task.destination_path = dest_dir
    task.destination_name = name
    task.automated = True
    task.replace_existing = True
    task.save = True
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    return dest_dir + '/' + name

tex_dir = '/Game/Imported/Environment/Textures'
if not unreal.EditorAssetLibrary.does_directory_exist(tex_dir):
    unreal.EditorAssetLibrary.make_directory(tex_dir)

city_tex_path = r'D:/myGame/RawImport/Environment/citybits_texture.png'
hex_tex_path = r'D:/myGame/RawImport/Environment/hexagons_medieval.png'
city_tex = None
hex_tex = None
if os.path.exists(city_tex_path):
    city_tex = ensure_tex(city_tex_path, tex_dir, 'citybits_texture')
    unreal.log('CITY_TEX ' + str(city_tex))
if os.path.exists(hex_tex_path):
    hex_tex = ensure_tex(hex_tex_path, tex_dir, 'hexagons_medieval')
    unreal.log('HEX_TEX ' + str(hex_tex))

def make_mat(name, tex_path):
    mat_path = '/Game/Imported/Environment/' + name
    if unreal.EditorAssetLibrary.does_asset_exist(mat_path):
        mat = unreal.EditorAssetLibrary.load_asset(mat_path)
    else:
        asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
        factory = unreal.MaterialFactoryNew()
        mat = asset_tools.create_asset(name, '/Game/Imported/Environment', unreal.Material, factory)
    if not mat or not tex_path:
        return mat
    tex = unreal.EditorAssetLibrary.load_asset(tex_path)
    if not tex:
        return mat
    # Create texture sample via material editing library if available
    try:
        unreal.MaterialEditingLibrary.delete_all_material_expressions(mat)
        tex_node = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -350, 0)
        tex_node.texture = tex
        unreal.MaterialEditingLibrary.connect_material_property(tex_node, 'RGB', unreal.MaterialProperty.MP_BASE_COLOR)
        unreal.MaterialEditingLibrary.recompile_material(mat)
        unreal.EditorAssetLibrary.save_asset(mat.get_path_name())
        unreal.log('MAT_OK ' + name)
    except Exception as e:
        unreal.log_warning('MAT_FAIL {} {}'.format(name, e))
    return mat

city_mat = make_mat('M_KayKitCity', city_tex)
hex_mat = make_mat('M_KayKitHex', hex_tex)

def apply_mat(mesh_path, mat):
    if not mat:
        return
    if not unreal.EditorAssetLibrary.does_asset_exist(mesh_path):
        unreal.log('MISS_MESH ' + mesh_path)
        return
    mesh = unreal.EditorAssetLibrary.load_asset(mesh_path)
    if not isinstance(mesh, unreal.StaticMesh):
        unreal.log('NOT_SM ' + mesh_path)
        return
    try:
        # slot 0
        unreal.EditorStaticMeshLibrary.set_nanite_settings  # touch module
    except Exception:
        pass
    try:
        mats = mesh.static_materials
        # Use StaticMeshEditorSubsystem if available
        sms = unreal.get_engine_subsystem(unreal.StaticMeshEditorSubsystem)
        if sms:
            sms.set_material_slot_for_mesh(mesh, 0, mat)
            unreal.EditorAssetLibrary.save_asset(mesh_path)
            unreal.log('APPLIED ' + mesh_path)
            return
    except Exception as e:
        unreal.log_warning('SMS_FAIL {}'.format(e))
    try:
        mesh.set_material(0, mat)
        unreal.EditorAssetLibrary.save_asset(mesh_path)
        unreal.log('APPLIED_SET ' + mesh_path)
    except Exception as e:
        unreal.log_warning('SET_FAIL {} {}'.format(mesh_path, e))

for letter in list('ABCDEFGH'):
    apply_mat('/Game/Imported/Environment/building_{}_KayKitCity'.format(letter), city_mat)
apply_mat('/Game/Imported/Environment/watertower_KayKitCity', city_mat)
apply_mat('/Game/Imported/Props/streetlight_KayKitCity', city_mat)
for n in ['building_home_A_KayKitHex','building_home_B_KayKitHex','building_tavern_KayKitHex','building_church_KayKitHex','building_barracks_KayKitHex','building_blacksmith_KayKitHex','building_market_KayKitHex','building_castle_KayKitHex','building_tower_A_KayKitHex']:
    apply_mat('/Game/Imported/Environment/' + n, hex_mat)

unreal.EditorAssetLibrary.save_directory('/Game/Imported', only_if_is_dirty=False, recursive=True)
unreal.log('MAT_ASSIGN_DONE')
