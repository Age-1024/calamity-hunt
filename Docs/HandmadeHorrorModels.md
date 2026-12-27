# Handmade Horror Models

Original Blender-procedural props for 万煞猎场.

## How they were made
- Tool: Blender 5.3.1 (GPL-3.0-or-later), installed to D:\Tools\Blender
- Script: RawImport/../ and D:\myGame-build-logs\handmade-models\build_handmade_horror.py
- Method: procedural bmesh modeling, bevel/subsurf, principled materials, FBX export
- Agent skill reference researched: https://github.com/EL4CTEO/blender-skills (MIT)
- Image-to-3D rejected for this machine: TRELLIS.2 needs ~24GB VRAM; Hunyuan3D-2.1 needs ~10GB and uses a territory-limited community license. Laptop GPU is RTX 4060 Laptop 8GB.

## Assets
- HM_AltarStone, HM_Gravestone, HM_Coffin, HM_Skull, HM_BonePile, HM_SpiritWraith
- HM_DeadTree, HM_RuinedPillar

## Import
UE Python: Content/Python/ue_import_handmade.py
Content path: /Game/Imported/Props/HandmadeHorror and Environment/HandmadeHorror

## Honest quality note
These are original mid-poly procedural props, not scanned AAA photogrammetry.
