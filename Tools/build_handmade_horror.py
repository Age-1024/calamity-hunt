#!/usr/bin/env python3
# Handmade horror props for Calamity Hunt. Blender 5.3 procedural modeling.
# Workflow inspired by EL4CTEO/blender-skills (MIT). This script: MIT.
import bpy, bmesh, math, os
from mathutils import Vector, noise

OUT_DIR = r"D:\myGame\RawImport\Props\HandmadeHorror"
ENV_DIR = r"D:\myGame\RawImport\Environment\HandmadeHorror"
BLEND_OUT = r"D:\myGame-build-logs\handmade-models\calamity_handmade_horror.blend"

def ensure_dirs():
    os.makedirs(OUT_DIR, exist_ok=True)
    os.makedirs(ENV_DIR, exist_ok=True)
    os.makedirs(os.path.dirname(BLEND_OUT), exist_ok=True)

def reset_scene():
    bpy.ops.wm.read_factory_settings(use_empty=True)

def new_object(name, mesh):
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    return obj

def shade_smooth(obj):
    for poly in obj.data.polygons:
        poly.use_smooth = True

def add_bevel(obj, width=0.01, segments=3):
    m = obj.modifiers.new(name="Bevel", type='BEVEL')
    m.width = width
    m.segments = segments
    m.limit_method = 'ANGLE'
    m.angle_limit = math.radians(30)

def add_subsurf(obj, levels=2):
    m = obj.modifiers.new(name="Subsurf", type='SUBSURF')
    m.levels = levels
    m.render_levels = levels

def apply_mods(obj):
    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    for m in list(obj.modifiers):
        try:
            bpy.ops.object.modifier_apply(modifier=m.name)
        except Exception as e:
            print('mod fail', m.name, e)
    obj.select_set(False)

def make_mat(name, color, roughness=0.75, metallic=0.0, specular=0.3):
    mat = bpy.data.materials.new(name=name)
    mat.use_nodes = True
    bsdf = mat.node_tree.nodes.get("Principled BSDF")
    if bsdf:
        bsdf.inputs["Base Color"].default_value = (*color, 1.0)
        if "Roughness" in bsdf.inputs:
            bsdf.inputs["Roughness"].default_value = roughness
        if "Metallic" in bsdf.inputs:
            bsdf.inputs["Metallic"].default_value = metallic
        for key in ("Specular IOR Level", "Specular"):
            if key in bsdf.inputs:
                bsdf.inputs[key].default_value = specular
                break
    return mat

def assign_mat(obj, mat):
    if obj.data.materials:
        obj.data.materials[0] = mat
    else:
        obj.data.materials.append(mat)

def bm_to_obj(name, bm):
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    return new_object(name, mesh)

def displace_vertices(obj, amount=0.02, scale=2.5, seed=0):
    for v in obj.data.vertices:
        n = noise.noise(v.co * scale + Vector((seed, seed * 0.3, seed * 0.7)))
        v.co += v.normal * (n * amount)

def export_fbx(obj_names, path):
    bpy.ops.object.select_all(action='DESELECT')
    for n in obj_names:
        o = bpy.data.objects.get(n)
        if o:
            o.select_set(True)
            bpy.context.view_layer.objects.active = o
    bpy.ops.export_scene.fbx(
        filepath=path, use_selection=True, apply_scale_options='FBX_SCALE_ALL',
        axis_forward='-Z', axis_up='Y', object_types={'MESH'},
        mesh_smooth_type='FACE', use_mesh_modifiers=True,
        embed_textures=False, path_mode='AUTO', add_leaf_bones=False)
    print('Exported', path, os.path.getsize(path))

def clear_objects():
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete(use_global=False)
    for b in list(bpy.data.meshes):
        bpy.data.meshes.remove(b)
    for m in list(bpy.data.materials):
        bpy.data.materials.remove(m)

def join_selected(active_name, out_name):
    bpy.ops.object.select_all(action='SELECT')
    bpy.context.view_layer.objects.active = bpy.data.objects[active_name]
    bpy.ops.object.join()
    joined = bpy.context.view_layer.objects.active
    joined.name = out_name
    return joined

def build_altar():
    clear_objects()
    stone = make_mat("HM_StoneDark", (0.22, 0.20, 0.18), 0.92)
    moss = make_mat("HM_Moss", (0.12, 0.18, 0.10), 0.95)
    blood = make_mat("HM_Blood", (0.35, 0.02, 0.03), 0.55, 0.0, 0.5)
    gold = make_mat("HM_Gold", (0.72, 0.55, 0.18), 0.35, 0.65)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 2.4; v.co.y *= 2.0; v.co.z *= 0.35; v.co.z += 0.175
    base = bm_to_obj("HM_AltarBase", bm); assign_mat(base, stone)
    add_bevel(base, 0.04, 3); apply_mods(base); displace_vertices(base, 0.015, 1.8, 1); shade_smooth(base)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 1.7; v.co.y *= 1.4; v.co.z *= 0.28; v.co.z += 0.55
    mid = bm_to_obj("HM_AltarMid", bm); assign_mat(mid, stone)
    add_bevel(mid, 0.03, 3); apply_mods(mid); displace_vertices(mid, 0.012, 2.2, 2); shade_smooth(mid)
    bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=12, radius1=0.45, radius2=0.38, depth=1.2)
    for v in bm.verts: v.co.z += 1.2
    pillar = bm_to_obj("HM_AltarPillar", bm); assign_mat(pillar, stone)
    add_bevel(pillar, 0.02, 2); apply_mods(pillar); displace_vertices(pillar, 0.02, 3.0, 3); shade_smooth(pillar)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 1.1; v.co.y *= 0.95; v.co.z *= 0.18; v.co.z += 1.9
    cap = bm_to_obj("HM_AltarCap", bm); assign_mat(cap, moss); add_bevel(cap, 0.025, 2); apply_mods(cap); shade_smooth(cap)
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=16, v_segments=8, radius=0.28)
    for v in bm.verts:
        if v.co.z > 0: v.co.z *= 0.35
        v.co.z += 2.05
    bowl = bm_to_obj("HM_AltarBlood", bm); assign_mat(bowl, blood); shade_smooth(bowl)
    for i, (x, y) in enumerate([(-1.0, -0.8), (1.0, -0.8), (-1.0, 0.8), (1.0, 0.8)]):
        bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=6, radius1=0.12, radius2=0.01, depth=0.7)
        for v in bm.verts:
            v.co.x += x; v.co.y += y; v.co.z += 0.55
        sp = bm_to_obj(f"HM_AltarSpike{i}", bm); assign_mat(sp, gold); shade_smooth(sp)
    join_selected("HM_AltarBase", "HM_AltarStone")
    export_fbx(["HM_AltarStone"], os.path.join(OUT_DIR, "HM_AltarStone.fbx"))

def build_gravestone():
    clear_objects()
    stone = make_mat("HM_GraveStone", (0.28, 0.28, 0.26), 0.9)
    moss = make_mat("HM_GraveMoss", (0.15, 0.22, 0.12), 0.95)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 0.55; v.co.y *= 0.12; v.co.z *= 1.1; v.co.z += 0.55
        if v.co.z > 0.9: v.co.z += 0.15 * (1.0 - abs(v.co.x) / 0.55)
    slab = bm_to_obj("HM_GraveSlab", bm); assign_mat(slab, stone)
    add_bevel(slab, 0.02, 3); add_subsurf(slab, 1); apply_mods(slab); displace_vertices(slab, 0.01, 4.0, 7); shade_smooth(slab)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 0.75; v.co.y *= 0.28; v.co.z *= 0.12; v.co.z += 0.06
    base = bm_to_obj("HM_GraveBase", bm); assign_mat(base, moss); add_bevel(base, 0.015, 2); apply_mods(base)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 0.35; v.co.y *= 0.08; v.co.z *= 0.08; v.co.z += 0.95
    bar = bm_to_obj("HM_GraveBar", bm); assign_mat(bar, stone)
    join_selected("HM_GraveSlab", "HM_Gravestone")
    export_fbx(["HM_Gravestone"], os.path.join(OUT_DIR, "HM_Gravestone.fbx"))

def build_coffin():
    clear_objects()
    wood = make_mat("HM_CoffinWood", (0.18, 0.10, 0.06), 0.85)
    iron = make_mat("HM_CoffinIron", (0.15, 0.15, 0.16), 0.55, 0.7)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 0.55 * (1.05 if v.co.y < 0 else 0.85)
        v.co.y *= 1.1; v.co.z *= 0.32; v.co.z += 0.22
    body = bm_to_obj("HM_CoffinBody", bm); assign_mat(body, wood)
    add_bevel(body, 0.02, 2); apply_mods(body); displace_vertices(body, 0.008, 3.5, 9); shade_smooth(body)
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= 0.56 * (1.05 if v.co.y < 0 else 0.85)
        v.co.y *= 1.12; v.co.z *= 0.08; v.co.z += 0.48
    lid = bm_to_obj("HM_CoffinLid", bm); assign_mat(lid, wood)
    add_bevel(lid, 0.015, 2); apply_mods(lid)
    lid.rotation_euler[0] = math.radians(-12); lid.location.z += 0.05; shade_smooth(lid)
    for i, y in enumerate([-0.6, 0.0, 0.55]):
        bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
        for v in bm.verts:
            v.co.x *= 0.58; v.co.y *= 0.06; v.co.z *= 0.34; v.co.y += y; v.co.z += 0.22
        band = bm_to_obj(f"HM_CoffinBand{i}", bm); assign_mat(band, iron)
    join_selected("HM_CoffinBody", "HM_Coffin")
    export_fbx(["HM_Coffin"], os.path.join(OUT_DIR, "HM_Coffin.fbx"))

def build_skull():
    clear_objects()
    bone = make_mat("HM_Bone", (0.82, 0.78, 0.62), 0.7)
    dark = make_mat("HM_BoneDark", (0.12, 0.10, 0.08), 0.9)
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=24, v_segments=16, radius=0.5)
    for v in bm.verts:
        v.co.y *= 1.15; v.co.z *= 0.95
        if v.co.z < -0.05: v.co.z *= 0.55; v.co.z -= 0.05
        if abs(v.co.x) > 0.25 and v.co.z < 0.1 and v.co.y > -0.1: v.co.x *= 0.92
    cran = bm_to_obj("HM_SkullCranium", bm); assign_mat(cran, bone)
    add_subsurf(cran, 2); apply_mods(cran); displace_vertices(cran, 0.012, 5.0, 11); shade_smooth(cran)
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=16, v_segments=10, radius=0.32)
    for v in bm.verts:
        v.co.y *= 1.1; v.co.z *= 0.55; v.co.z -= 0.38; v.co.y += 0.05
        if v.co.z > -0.25: v.co.z = -0.25 + (v.co.z + 0.25) * 0.2
    jaw = bm_to_obj("HM_SkullJaw", bm); assign_mat(jaw, bone); add_subsurf(jaw, 1); apply_mods(jaw); shade_smooth(jaw)
    for i, x in enumerate([-0.18, 0.18]):
        bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=12, v_segments=8, radius=0.12)
        for v in bm.verts:
            v.co.x += x; v.co.y -= 0.35; v.co.z += 0.08
        eye = bm_to_obj(f"HM_SkullEye{i}", bm); assign_mat(eye, dark)
    bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=6, radius1=0.07, radius2=0.02, depth=0.15)
    for v in bm.verts:
        v.co.y -= 0.42; v.co.z -= 0.05
    nose = bm_to_obj("HM_SkullNose", bm); assign_mat(nose, dark); nose.rotation_euler[0] = math.radians(90)
    join_selected("HM_SkullCranium", "HM_Skull")
    joined = bpy.data.objects["HM_Skull"]
    joined.scale = (0.22, 0.22, 0.22)
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    export_fbx(["HM_Skull"], os.path.join(OUT_DIR, "HM_Skull.fbx"))

def build_bone_pile():
    clear_objects()
    bone = make_mat("HM_BonePile", (0.78, 0.74, 0.58), 0.72)
    dirt = make_mat("HM_Dirt", (0.2, 0.14, 0.08), 0.95)
    for i in range(14):
        bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=8, radius1=0.04, radius2=0.03, depth=0.55)
        for v in bm.verts: v.co.x += 0.08 * math.sin(v.co.z * 3.0)
        o = bm_to_obj(f"HM_Bone{i}", bm); assign_mat(o, bone)
        ang = i * 25.7; r = 0.12 + (i % 4) * 0.05
        o.location = (math.cos(math.radians(ang)) * r, math.sin(math.radians(ang)) * r, 0.05 + (i % 3) * 0.04)
        o.rotation_euler = (math.radians(70 + (i % 5) * 8), math.radians(ang), math.radians(i * 17))
        shade_smooth(o)
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=16, v_segments=8, radius=0.28)
    for v in bm.verts:
        if v.co.z < 0: v.co.z *= 0.2
        v.co.z *= 0.45
    mound = bm_to_obj("HM_BoneMound", bm); assign_mat(mound, dirt)
    join_selected("HM_BoneMound", "HM_BonePile")
    export_fbx(["HM_BonePile"], os.path.join(OUT_DIR, "HM_BonePile.fbx"))

def build_dead_tree():
    clear_objects()
    bark = make_mat("HM_Bark", (0.16, 0.12, 0.09), 0.95)
    bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=10, radius1=0.35, radius2=0.18, depth=3.5)
    for v in bm.verts:
        v.co.z += 1.75; v.co.x += 0.15 * math.sin(v.co.z * 1.2)
    trunk = bm_to_obj("HM_TreeTrunk", bm); assign_mat(trunk, bark)
    add_bevel(trunk, 0.02, 2); apply_mods(trunk); displace_vertices(trunk, 0.03, 2.0, 13); shade_smooth(trunk)
    for i, (yaw, pitch, length, rad, z) in enumerate([
        (30, 55, 1.6, 0.08, 2.4), (-40, 50, 1.4, 0.07, 2.8), (120, 45, 1.8, 0.09, 2.2),
        (-150, 60, 1.3, 0.06, 3.1), (80, 35, 1.1, 0.05, 3.3), (-90, 40, 1.2, 0.055, 2.6)]):
        bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=6, radius1=rad, radius2=0.01, depth=length)
        o = bm_to_obj(f"HM_Branch{i}", bm); assign_mat(o, bark)
        o.location = (0.0, 0.0, z); o.rotation_euler = (math.radians(pitch), 0.0, math.radians(yaw)); shade_smooth(o)
    join_selected("HM_TreeTrunk", "HM_DeadTree")
    export_fbx(["HM_DeadTree"], os.path.join(ENV_DIR, "HM_DeadTree.fbx"))

def build_ruined_pillar():
    clear_objects()
    stone = make_mat("HM_RuinStone", (0.32, 0.30, 0.28), 0.88)
    bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=8, radius1=0.4, radius2=0.35, depth=2.4)
    for v in bm.verts:
        v.co.z += 1.2
        if v.co.z > 2.0 and v.co.x > 0: v.co.z -= 0.35
    o = bm_to_obj("HM_RuinedPillar", bm); assign_mat(o, stone)
    add_bevel(o, 0.025, 2); apply_mods(o); displace_vertices(o, 0.025, 2.5, 17); shade_smooth(o)
    for i in range(5):
        bm = bmesh.new(); bmesh.ops.create_cube(bm, size=0.2 + i * 0.03)
        r = bm_to_obj(f"HM_Rubble{i}", bm); assign_mat(r, stone)
        r.location = (math.cos(i)*0.5, math.sin(i)*0.5, 0.08)
        r.rotation_euler = (i*0.4, i*0.2, i*0.5)
    join_selected("HM_RuinedPillar", "HM_RuinedPillar")
    export_fbx(["HM_RuinedPillar"], os.path.join(ENV_DIR, "HM_RuinedPillar.fbx"))

def build_spirit():
    clear_objects()
    spirit = make_mat("HM_Spirit", (0.55, 0.75, 0.85), 0.35, 0.0, 0.8)
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=20, v_segments=12, radius=0.35)
    for v in bm.verts:
        v.co.z *= 1.4; v.co.z += 0.9; v.co.x *= 0.75; v.co.y *= 0.75
    head = bm_to_obj("HM_SpiritHead", bm); assign_mat(head, spirit)
    add_subsurf(head, 2); apply_mods(head); shade_smooth(head)
    bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=12, radius1=0.45, radius2=0.05, depth=1.6)
    for v in bm.verts:
        v.co.z += 0.3; v.co.x += 0.1 * math.sin(v.co.z * 4)
    body = bm_to_obj("HM_SpiritBody", bm); assign_mat(body, spirit); shade_smooth(body)
    join_selected("HM_SpiritHead", "HM_SpiritWraith")
    export_fbx(["HM_SpiritWraith"], os.path.join(OUT_DIR, "HM_SpiritWraith.fbx"))

def main():
    ensure_dirs(); reset_scene()
    build_altar(); build_gravestone(); build_coffin(); build_skull()
    build_bone_pile(); build_dead_tree(); build_ruined_pillar(); build_spirit()
    bpy.ops.wm.save_as_mainfile(filepath=BLEND_OUT)
    print('DONE')
    for root, dirs, files in os.walk(r"D:\myGame\RawImport"):
        for f in files:
            if f.startswith('HM_'):
                p = os.path.join(root, f); print(p, os.path.getsize(p))

if __name__ == '__main__':
    main()
