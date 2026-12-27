import unreal
paths = [
 "/Game/Imported/Props/HandmadeHorror/HM_AltarStone",
 "/Game/Imported/Props/HandmadeHorror/HM_Gravestone1",
 "/Game/Imported/Props/HandmadeHorror/HM_Coffin",
 "/Game/Imported/Props/HandmadeHorror/HM_Skull",
 "/Game/Imported/Props/HandmadeHorror/HM_BonePile1",
 "/Game/Imported/Props/HandmadeHorror/HM_SpiritWraith",
 "/Game/Imported/Environment/HandmadeHorror/HM_DeadTree",
 "/Game/Imported/Environment/HandmadeHorror/HM_RuinedPillar",
]
for p in paths:
    a = unreal.EditorAssetLibrary.load_asset(p)
    if not a:
        unreal.log_warning("MISSING " + p)
        continue
    if isinstance(a, unreal.StaticMesh):
        b = a.get_bounds()
        # box extent
        unreal.log("MESH {} box={}".format(p, a.get_bounding_box()))
    else:
        unreal.log("TYPE {} {}".format(p, type(a)))
unreal.log("INSPECT_DONE")
