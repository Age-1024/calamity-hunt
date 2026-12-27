import unreal
paths = [
 '/Game/Imported/Props/ammo_box',
 '/Game/Imported/Props/wooden_crate_01',
 '/Game/Imported/Props/Barrel_01',
 '/Game/Imported/Props/barrel_large_KayKit',
 '/Game/Imported/Environment/dead_tree_trunk',
 '/Game/Imported/Environment/WallLow_Kenney',
 '/Game/Imported/Props/wall_KayKit',
 '/Game/Imported/Environment/Castle_Wall',
]
for p in paths:
    if not unreal.EditorAssetLibrary.does_asset_exist(p):
        unreal.log('MISSING ' + p)
        continue
    data = unreal.EditorAssetLibrary.find_asset_data(p)
    asset = unreal.EditorAssetLibrary.load_asset(p)
    cls = asset.get_class().get_name() if asset else 'None'
    unreal.log('ASSET {} class={} path={}'.format(p, cls, data.package_name if data else '?'))
    if isinstance(asset, unreal.StaticMesh):
        unreal.log('  StaticMesh OK verts~')
    # list related
    assets = unreal.EditorAssetLibrary.list_assets('/'.join(p.split('/')[:-1]), recursive=False, include_folder=False)
    for a in assets:
        if p.split('/')[-1].lower() in a.lower():
            ad = unreal.EditorAssetLibrary.find_asset_data(a)
            aa = unreal.EditorAssetLibrary.load_asset(a)
            unreal.log('  related {} class={}'.format(a, aa.get_class().get_name() if aa else '?'))
unreal.log('INSPECT_DONE')
