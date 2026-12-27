// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityVisualKit.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

UStaticMesh* FCalamityVisualKit::MeshCube()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
}

UStaticMesh* FCalamityVisualKit::MeshCylinder()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
}

UStaticMesh* FCalamityVisualKit::MeshSphere()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
}

UStaticMesh* FCalamityVisualKit::MeshCone()
{
	return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
}
UStaticMesh* FCalamityVisualKit::LoadImportedMesh(const TCHAR* ContentPath)
{
	return LoadObject<UStaticMesh>(nullptr, ContentPath);
}

UStaticMesh* FCalamityVisualKit::MeshRifle()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Weapons/Rifle_BoltAction.Rifle_BoltAction"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Weapons/bolt_action_rifle_7_62.bolt_action_rifle_7_62"))) return M;
	return MeshCube();
}

UStaticMesh* FCalamityVisualKit::MeshBlaster()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Weapons/Blaster_Kenney.Blaster_Kenney"))) return M;
	return MeshRifle();
}

UStaticMesh* FCalamityVisualKit::MeshCrate()
{
	// FBX imports often name the Material after the file and the StaticMesh as *1 / *11.
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/wooden_crate_011.wooden_crate_011"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/wooden_crate_01.wooden_crate_01"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/cardboard_box_011.cardboard_box_011"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/cardboard_box_01.cardboard_box_01"))) return M;
	return MeshCube();
}

UStaticMesh* FCalamityVisualKit::MeshAmmoBox()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/ammo_box1.ammo_box1"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/ammo_box.ammo_box"))) return M;
	return MeshCrate();
}

UStaticMesh* FCalamityVisualKit::MeshBarrel()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/barrel_large_KayKit.barrel_large_KayKit"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/Barrel_011.Barrel_011"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/Barrel_01.Barrel_01"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/Survival_Barrel.Survival_Barrel"))) return M;
	return MeshCylinder();
}

UStaticMesh* FCalamityVisualKit::MeshTree()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/RealisticHorror/dead_tree_trunk_021.dead_tree_trunk_021"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/RealisticHorror/dead_tree_trunk_02.dead_tree_trunk_02"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/RealisticHorror/tree_stump_011.tree_stump_011"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/RealisticHorror/tree_stump_01.tree_stump_01"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/RealisticHorror/tree_stump_021.tree_stump_021"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/RealisticHorror/tree_stump_02.tree_stump_02"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/dead_tree_trunk1.dead_tree_trunk1"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/dead_tree_trunk.dead_tree_trunk"))) return M;
	return MeshCylinder();
}

UStaticMesh* FCalamityVisualKit::MeshWallHigh()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Castle_Wall.Castle_Wall"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/WallHigh_Kenney.WallHigh_Kenney"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/wall_KayKit.wall_KayKit"))) return M;
	return MeshCube();
}

UStaticMesh* FCalamityVisualKit::MeshWallLow()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/WallLow_Kenney.WallLow_Kenney"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/wall_KayKit.wall_KayKit"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Castle_Wall.Castle_Wall"))) return M;
	return MeshCube();
}

UStaticMesh* FCalamityVisualKit::MeshCreature()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Creatures/character-ghost.character-ghost"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Creatures/character-zombie.character-zombie"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Creatures/character-skeleton.character-skeleton"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Creatures/character-vampire.character-vampire"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Creatures/Vuena_Zombie.Vuena_Zombie"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Creatures/torso.torso"))) return M;
	return MeshCylinder();
}

USkeletalMesh* FCalamityVisualKit::SkelHunter(int32 Variant)
{
	const int32 V = Variant < 0 ? 0 : Variant;
	const TCHAR* Paths[3][2] = {
		{ TEXT("/Game/Imported/Characters/Hunter_Knight.Hunter_Knight"), TEXT("/Game/Imported/Characters/Vuena_Knight.Vuena_Knight") },
		{ TEXT("/Game/Imported/Characters/Hunter_Barbarian.Hunter_Barbarian"), TEXT("/Game/Imported/Characters/Hunter_Rogue.Hunter_Rogue") },
		{ TEXT("/Game/Imported/Characters/Hunter_RogueHooded.Hunter_RogueHooded"), TEXT("/Game/Imported/Characters/Hunter_Mage.Hunter_Mage") }
	};
	for (int32 i = 0; i < 2; ++i)
	{
		if (USkeletalMesh* M = LoadObject<USkeletalMesh>(nullptr, Paths[V % 3][i]))
		{
			return M;
		}
	}
	if (USkeletalMesh* M = LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Imported/Characters/Vuena_Hero.Vuena_Hero"))) return M;
	if (USkeletalMesh* M = LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Imported/Characters/KenneyBlocky/character-a.character-a"))) return M;
	return nullptr;
}

UStaticMesh* FCalamityVisualKit::MeshHunter(int32 Variant)
{
	// KayKit/Vuena characters import as skeletal; static fallback kept for any true static packs.
	(void)Variant;
	return nullptr;
}

UStaticMesh* FCalamityVisualKit::MeshBuilding(int32 Variant)
{
	const TCHAR* City[] = {
		TEXT("/Game/Imported/Environment/building_A_KayKitCity.building_A_KayKitCity"),
		TEXT("/Game/Imported/Environment/building_B_KayKitCity.building_B_KayKitCity"),
		TEXT("/Game/Imported/Environment/building_C_KayKitCity.building_C_KayKitCity"),
		TEXT("/Game/Imported/Environment/building_D_KayKitCity.building_D_KayKitCity"),
		TEXT("/Game/Imported/Environment/building_E_KayKitCity.building_E_KayKitCity"),
		TEXT("/Game/Imported/Environment/building_F_KayKitCity.building_F_KayKitCity"),
		TEXT("/Game/Imported/Environment/building_G_KayKitCity.building_G_KayKitCity"),
		TEXT("/Game/Imported/Environment/building_H_KayKitCity.building_H_KayKitCity")
	};
	const TCHAR* Hex[] = {
		TEXT("/Game/Imported/Environment/building_home_A_KayKitHex.building_home_A_KayKitHex"),
		TEXT("/Game/Imported/Environment/building_home_B_KayKitHex.building_home_B_KayKitHex"),
		TEXT("/Game/Imported/Environment/building_tavern_KayKitHex.building_tavern_KayKitHex"),
		TEXT("/Game/Imported/Environment/building_church_KayKitHex.building_church_KayKitHex"),
		TEXT("/Game/Imported/Environment/building_barracks_KayKitHex.building_barracks_KayKitHex"),
		TEXT("/Game/Imported/Environment/building_blacksmith_KayKitHex.building_blacksmith_KayKitHex"),
		TEXT("/Game/Imported/Environment/building_market_KayKitHex.building_market_KayKitHex"),
		TEXT("/Game/Imported/Environment/building_castle_KayKitHex.building_castle_KayKitHex")
	};
	const int32 V = Variant < 0 ? 0 : Variant;
	if (UStaticMesh* M = LoadImportedMesh(City[V % UE_ARRAY_COUNT(City)])) return M;
	if (UStaticMesh* M = LoadImportedMesh(Hex[V % UE_ARRAY_COUNT(Hex)])) return M;
	if (V % 3 == 0)
	{
		if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Building_SuburbanA.Building_SuburbanA"))) return M;
	}
	else if (V % 3 == 1)
	{
		if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Building_SuburbanB.Building_SuburbanB"))) return M;
	}
	else
	{
		if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Building_SuburbanC.Building_SuburbanC"))) return M;
	}
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Building_SuburbanA.Building_SuburbanA"))) return M;
	return MeshCube();
}

UStaticMesh* FCalamityVisualKit::MeshCastleTower()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Castle_TowerBase.Castle_TowerBase"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/Castle_TowerSquare.Castle_TowerSquare"))) return M;
	return MeshCylinder();
}


UStaticMesh* FCalamityVisualKit::MeshHorrorProp(const TCHAR* AssetName)
{
	if (!AssetName || !*AssetName)
	{
		return nullptr;
	}
	const FString EnvPath = FString::Printf(TEXT("/Game/Imported/Environment/Horror/%s.%s"), AssetName, AssetName);
	if (UStaticMesh* M = LoadImportedMesh(*EnvPath)) return M;
	const FString PropPath = FString::Printf(TEXT("/Game/Imported/Props/Horror/%s.%s"), AssetName, AssetName);
	if (UStaticMesh* M = LoadImportedMesh(*PropPath)) return M;
	const FString CreaturePath = FString::Printf(TEXT("/Game/Imported/Creatures/%s.%s"), AssetName, AssetName);
	return LoadImportedMesh(*CreaturePath);
}

UStaticMesh* FCalamityVisualKit::MeshAltarStone()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/HandmadeHorror/HM_AltarStone.HM_AltarStone"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("altar-stone"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("altar-wood"))) return M;
	return nullptr;
}


UStaticMesh* FCalamityVisualKit::MeshCoffin()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/HandmadeHorror/HM_Coffin.HM_Coffin"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("coffin"))) return M;
	return MeshHorrorProp(TEXT("coffin-old"));
}


UStaticMesh* FCalamityVisualKit::MeshGrave()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/HandmadeHorror/HM_Gravestone1.HM_Gravestone1"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("gravestone-cross"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("grave"))) return M;
	return MeshHorrorProp(TEXT("gravestone-bevel"));
}


UStaticMesh* FCalamityVisualKit::MeshCrypt()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/HandmadeHorror/HM_RuinedPillar.HM_RuinedPillar"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("crypt-large"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("crypt"))) return M;
	return MeshHorrorProp(TEXT("crypt-a"));
}


UStaticMesh* FCalamityVisualKit::MeshHorrorFence()
{
	if (UStaticMesh* M = MeshHorrorProp(TEXT("iron-fence"))) return M;
	if (UStaticMesh* M = MeshHorrorProp(TEXT("fence"))) return M;
	return MeshHorrorProp(TEXT("fence-damaged"));
}

UStaticMesh* FCalamityVisualKit::MeshHorrorPine()
{
	return MeshTree();
}

USkeletalMesh* FCalamityVisualKit::SkelHorrorCreature(int32 Variant)
{
	const TCHAR* Paths[] = {
		TEXT("/Game/Imported/Creatures/Vuena_Zombie.Vuena_Zombie"),
		TEXT("/Game/Imported/Creatures/character-zombie.character-zombie"),
		TEXT("/Game/Imported/Creatures/RealisticHorror/full-skeleton.full-skeleton"),
		TEXT("/Game/Imported/Creatures/RealisticHorror/sitting-skeleton.sitting-skeleton"),
		TEXT("/Game/Imported/Creatures/Skeleton_Warrior.Skeleton_Warrior"),
		TEXT("/Game/Imported/Creatures/Skeleton_Minion.Skeleton_Minion"),
		TEXT("/Game/Imported/Creatures/character-ghost.character-ghost")
	};
	const int32 V = Variant < 0 ? 0 : Variant;
	for (int32 i = 0; i < UE_ARRAY_COUNT(Paths); ++i)
	{
		const int32 Idx = (V + i) % UE_ARRAY_COUNT(Paths);
		if (USkeletalMesh* M = LoadObject<USkeletalMesh>(nullptr, Paths[Idx]))
		{
			return M;
		}
	}
	return nullptr;
}


UStaticMesh* FCalamityVisualKit::MeshRealisticProp(const TCHAR* AssetName)
{
	if (!AssetName || !*AssetName)
	{
		return nullptr;
	}
	const FString PropPath = FString::Printf(TEXT("/Game/Imported/Props/RealisticHorror/%s.%s"), AssetName, AssetName);
	if (UStaticMesh* M = LoadImportedMesh(*PropPath)) return M;
	const FString EnvPath = FString::Printf(TEXT("/Game/Imported/Environment/RealisticHorror/%s.%s"), AssetName, AssetName);
	return LoadImportedMesh(*EnvPath);
}

UStaticMesh* FCalamityVisualKit::MeshRealisticTree()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Environment/HandmadeHorror/HM_DeadTree.HM_DeadTree"))) return M;
	return MeshTree();
}


UStaticMesh* FCalamityVisualKit::MeshBonePile()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/HandmadeHorror/HM_BonePile1.HM_BonePile1"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/RealisticHorror/Mound.Mound"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/RealisticHorror/bone.bone"))) return M;
	return MeshRealisticProp(TEXT("bone-pile"));
}


UStaticMesh* FCalamityVisualKit::MeshHumanSkull()
{
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/HandmadeHorror/HM_Skull.HM_Skull"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/RealisticHorror/Skull.Skull"))) return M;
	if (UStaticMesh* M = LoadImportedMesh(TEXT("/Game/Imported/Props/RealisticHorror/Skull_Top.Skull_Top"))) return M;
	if (UStaticMesh* M = MeshRealisticProp(TEXT("human-skull"))) return M;
	return MeshRealisticProp(TEXT("painted-skull"));
}


UStaticMesh* FCalamityVisualKit::MeshKayKitProp(const TCHAR* AssetName)
{
	const FString Path = FString::Printf(TEXT("/Game/Imported/Props/%s.%s"), AssetName, AssetName);
	if (UStaticMesh* M = LoadImportedMesh(*Path)) return M;
	return nullptr;
}



void FCalamityVisualKit::Tint(UStaticMeshComponent* Mesh, const FLinearColor& Color, float Roughness)
{
	if (!Mesh)
	{
		return;
	}
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!Base)
	{
		return;
	}
	if (UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Base, Mesh))
	{
		MID->SetVectorParameterValue(TEXT("Color"), Color);
		// BasicShapeMaterial only exposes Color reliably; Roughness kept for future materials.
		(void)Roughness;
		Mesh->SetMaterial(0, MID);
	}
}

UStaticMeshComponent* FCalamityVisualKit::AddPart(
	AActor* Owner,
	USceneComponent* AttachParent,
	const FName& Name,
	UStaticMesh* Mesh,
	const FVector& RelativeLocation,
	const FVector& RelativeScale,
	const FLinearColor& Color,
	const FRotator& RelativeRotation,
	bool bCastShadow)
{
	if (!Owner || !AttachParent || !Mesh)
	{
		return nullptr;
	}
	UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(Owner, Name);
	if (!Part)
	{
		return nullptr;
	}
	Part->SetupAttachment(AttachParent);
	Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Part->SetCastShadow(bCastShadow);
	Part->SetRelativeLocation(RelativeLocation);
	Part->SetRelativeRotation(RelativeRotation);
	Part->SetRelativeScale3D(RelativeScale);
	Part->SetStaticMesh(Mesh);
	Part->RegisterComponent();
	Tint(Part, Color);
	return Part;
}

void FCalamityVisualKit::SetPartVisibility(UStaticMeshComponent* Mesh, bool bOwnerNoSee, bool bOnlyOwnerSee)
{
	if (!Mesh)
	{
		return;
	}
	Mesh->SetOwnerNoSee(bOwnerNoSee);
	Mesh->SetOnlyOwnerSee(bOnlyOwnerSee);
}

void FCalamityVisualKit::BuildHunterBody(AActor* Owner, UStaticMeshComponent* BodyRoot, const FLinearColor& Suit, const FLinearColor& Accent, bool bOwnerNoSee, int32 Variant)
{
	if (!Owner || !BodyRoot)
	{
		return;
	}

	if (USkeletalMesh* ImportedHunter = SkelHunter(Variant))
	{
		BodyRoot->SetVisibility(false);
		BodyRoot->SetHiddenInGame(true);
		USkeletalMeshComponent* Skel = NewObject<USkeletalMeshComponent>(Owner, TEXT("ImportedHunterSkel"));
		if (Skel)
		{
			Skel->SetupAttachment(BodyRoot->GetAttachParent() ? BodyRoot->GetAttachParent() : BodyRoot);
			Skel->SetSkeletalMesh(ImportedHunter);
			Skel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Skel->SetCastShadow(true);
			Skel->SetRelativeLocation(FVector(0.0f, 0.0f, -96.0f));
			Skel->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
			Skel->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
			Skel->SetOwnerNoSee(bOwnerNoSee);
			Skel->RegisterComponent();
		}
		UE_LOG(LogTemp, Display, TEXT("CalamityHunterSkel variant=%d mesh=%s"), Variant, *ImportedHunter->GetName());
		return;
	}
	UStaticMesh* Cube = MeshCube();
	UStaticMesh* Sphere = MeshSphere();
	UStaticMesh* Cylinder = MeshCylinder();
	if (!Cube || !Sphere || !Cylinder)
	{
		return;
	}

	// BodyRoot is a tall cylinder used as the "spine" volume. Retint and keep as torso mass.
	BodyRoot->SetRelativeScale3D(FVector(0.55f, 0.45f, 1.05f));
	BodyRoot->SetRelativeLocation(FVector(0.0f, 0.0f, -40.0f));
	Tint(BodyRoot, Suit);
	SetPartVisibility(BodyRoot, bOwnerNoSee, false);

	auto Vis = [bOwnerNoSee](UStaticMeshComponent* M)
	{
		SetPartVisibility(M, bOwnerNoSee, false);
	};

	// Head
	Vis(AddPart(Owner, BodyRoot, TEXT("Head"), Sphere, FVector(0.0f, 0.0f, 85.0f), FVector(0.55f, 0.55f, 0.55f), FLinearColor(0.82f, 0.68f, 0.55f)));
	// Helmet ridge
	Vis(AddPart(Owner, BodyRoot, TEXT("Helmet"), Cube, FVector(0.0f, 0.0f, 100.0f), FVector(0.5f, 0.55f, 0.18f), Accent));
	// Chest plate
	Vis(AddPart(Owner, BodyRoot, TEXT("Chest"), Cube, FVector(0.0f, 0.0f, 35.0f), FVector(0.85f, 0.55f, 0.7f), Suit * 0.85f));
	// Shoulders
	Vis(AddPart(Owner, BodyRoot, TEXT("ShoulderL"), Sphere, FVector(0.0f, -45.0f, 55.0f), FVector(0.35f, 0.35f, 0.28f), Accent));
	Vis(AddPart(Owner, BodyRoot, TEXT("ShoulderR"), Sphere, FVector(0.0f, 45.0f, 55.0f), FVector(0.35f, 0.35f, 0.28f), Accent));
	// Arms
	Vis(AddPart(Owner, BodyRoot, TEXT("ArmL"), Cylinder, FVector(0.0f, -48.0f, 10.0f), FVector(0.18f, 0.18f, 0.7f), Suit, FRotator(0.0f, 0.0f, 12.0f)));
	Vis(AddPart(Owner, BodyRoot, TEXT("ArmR"), Cylinder, FVector(0.0f, 48.0f, 10.0f), FVector(0.18f, 0.18f, 0.7f), Suit, FRotator(0.0f, 0.0f, -12.0f)));
	// Legs
	Vis(AddPart(Owner, BodyRoot, TEXT("LegL"), Cylinder, FVector(0.0f, -18.0f, -70.0f), FVector(0.22f, 0.22f, 0.85f), Suit * 0.7f));
	Vis(AddPart(Owner, BodyRoot, TEXT("LegR"), Cylinder, FVector(0.0f, 18.0f, -70.0f), FVector(0.22f, 0.22f, 0.85f), Suit * 0.7f));
	// Boots
	Vis(AddPart(Owner, BodyRoot, TEXT("BootL"), Cube, FVector(8.0f, -18.0f, -115.0f), FVector(0.4f, 0.28f, 0.18f), FLinearColor(0.08f, 0.08f, 0.1f)));
	Vis(AddPart(Owner, BodyRoot, TEXT("BootR"), Cube, FVector(8.0f, 18.0f, -115.0f), FVector(0.4f, 0.28f, 0.18f), FLinearColor(0.08f, 0.08f, 0.1f)));
	// Backpack
	Vis(AddPart(Owner, BodyRoot, TEXT("Pack"), Cube, FVector(-28.0f, 0.0f, 25.0f), FVector(0.35f, 0.55f, 0.55f), FLinearColor(0.15f, 0.18f, 0.14f)));
}

void FCalamityVisualKit::BuildFirstPersonRifle(AActor* Owner, USceneComponent* Camera, UStaticMeshComponent* WeaponRoot, UPointLightComponent*& OutMuzzleLight)
{
	OutMuzzleLight = nullptr;
	if (!Owner || !Camera || !WeaponRoot)
	{
		return;
	}
	UStaticMesh* Cube = MeshCube();
	UStaticMesh* Cylinder = MeshCylinder();
	UStaticMesh* Sphere = MeshSphere();
	if (!Cube || !Cylinder || !Sphere)
	{
		return;
	}

	WeaponRoot->SetupAttachment(Camera);
	WeaponRoot->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponRoot->SetOnlyOwnerSee(true);
	WeaponRoot->SetOwnerNoSee(false);
	WeaponRoot->SetRelativeLocation(FVector(28.0f, 12.0f, -10.0f));
	WeaponRoot->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	WeaponRoot->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
	WeaponRoot->SetStaticMesh(Cube);
	UStaticMesh* ImportedRifle = MeshRifle();
	const bool bHasImportedRifle = ImportedRifle && ImportedRifle != MeshCube();
	if (bHasImportedRifle)
	{
		WeaponRoot->SetVisibility(true);
		WeaponRoot->SetStaticMesh(ImportedRifle);
		// Local +X is the muzzle. Yaw 0 points the barrel into the scene; a small yaw/pitch gives a held three-quarter view.
		WeaponRoot->SetRelativeLocation(FVector(40.0f, 16.0f, -12.0f));
		WeaponRoot->SetRelativeRotation(FRotator(-4.0f, 18.0f, 0.0f));
		WeaponRoot->SetRelativeScale3D(FVector(0.50f, 0.50f, 0.50f));
		WeaponRoot->SetOnlyOwnerSee(true);
		WeaponRoot->SetCastShadow(false);
		OutMuzzleLight = NewObject<UPointLightComponent>(Owner, TEXT("MuzzleFlashLight"));
		if (OutMuzzleLight)
		{
			OutMuzzleLight->SetupAttachment(WeaponRoot);
			OutMuzzleLight->SetRelativeLocation(FVector(80.0f, 0.0f, 10.0f));
			OutMuzzleLight->SetIntensity(0.0f);
			OutMuzzleLight->SetLightColor(FLinearColor(1.0f, 0.75f, 0.35f));
			OutMuzzleLight->SetAttenuationRadius(350.0f);
			OutMuzzleLight->SetCastShadows(false);
			OutMuzzleLight->RegisterComponent();
		}
		return;
	}
	WeaponRoot->SetVisibility(false); // root is invisible anchor; parts carry the look

	const FLinearColor Metal(0.12f, 0.13f, 0.15f);
	const FLinearColor Dark(0.05f, 0.05f, 0.06f);
	const FLinearColor Wood(0.28f, 0.16f, 0.08f);
	const FLinearColor Accent(0.75f, 0.55f, 0.15f);

	auto FP = [](UStaticMeshComponent* M)
	{
		if (M)
		{
			M->SetOnlyOwnerSee(true);
			M->SetOwnerNoSee(false);
			M->SetCastShadow(false);
		}
	};

	// Receiver
	FP(AddPart(Owner, WeaponRoot, TEXT("Receiver"), Cube, FVector(10.0f, 0.0f, 0.0f), FVector(0.55f, 0.12f, 0.14f), Metal, FRotator::ZeroRotator, false));
	// Barrel
	FP(AddPart(Owner, WeaponRoot, TEXT("Barrel"), Cylinder, FVector(55.0f, 0.0f, 2.0f), FVector(0.06f, 0.06f, 0.7f), Dark, FRotator(0.0f, 0.0f, 90.0f), false));
	// Stock
	FP(AddPart(Owner, WeaponRoot, TEXT("Stock"), Cube, FVector(-25.0f, 0.0f, -2.0f), FVector(0.35f, 0.1f, 0.12f), Wood, FRotator::ZeroRotator, false));
	// Magazine
	FP(AddPart(Owner, WeaponRoot, TEXT("Mag"), Cube, FVector(5.0f, 0.0f, -12.0f), FVector(0.12f, 0.08f, 0.22f), Dark, FRotator::ZeroRotator, false));
	// Handguard
	FP(AddPart(Owner, WeaponRoot, TEXT("Guard"), Cube, FVector(30.0f, 0.0f, -2.0f), FVector(0.28f, 0.11f, 0.1f), Metal * 1.2f, FRotator::ZeroRotator, false));
	// Sight
	FP(AddPart(Owner, WeaponRoot, TEXT("Sight"), Cube, FVector(18.0f, 0.0f, 10.0f), FVector(0.08f, 0.04f, 0.08f), Accent, FRotator::ZeroRotator, false));
	// Muzzle tip
	FP(AddPart(Owner, WeaponRoot, TEXT("Muzzle"), Cylinder, FVector(90.0f, 0.0f, 2.0f), FVector(0.08f, 0.08f, 0.12f), Metal, FRotator(0.0f, 0.0f, 90.0f), false));

	OutMuzzleLight = NewObject<UPointLightComponent>(Owner, TEXT("MuzzleFlashLight"));
	if (OutMuzzleLight)
	{
		OutMuzzleLight->SetupAttachment(WeaponRoot);
		OutMuzzleLight->SetRelativeLocation(FVector(95.0f, 0.0f, 2.0f));
		OutMuzzleLight->SetIntensity(0.0f);
		OutMuzzleLight->SetLightColor(FLinearColor(1.0f, 0.75f, 0.35f));
		OutMuzzleLight->SetAttenuationRadius(350.0f);
		OutMuzzleLight->SetCastShadows(false);
		OutMuzzleLight->RegisterComponent();
	}
}

void FCalamityVisualKit::BuildThirdPersonRifle(AActor* Owner, USceneComponent* AttachParent, const FLinearColor& Metal)
{
	if (!Owner || !AttachParent)
	{
		return;
	}
	UStaticMesh* Cube = MeshCube();
	UStaticMesh* Cylinder = MeshCylinder();
	if (!Cube || !Cylinder)
	{
		return;
	}
	AddPart(Owner, AttachParent, TEXT("TP_Receiver"), Cube, FVector(25.0f, 35.0f, 10.0f), FVector(0.55f, 0.1f, 0.12f), Metal);
	AddPart(Owner, AttachParent, TEXT("TP_Barrel"), Cylinder, FVector(60.0f, 35.0f, 12.0f), FVector(0.05f, 0.05f, 0.55f), Metal * 0.7f, FRotator(0.0f, 0.0f, 90.0f));
}

void FCalamityVisualKit::BuildCreatureBody(AActor* Owner, UStaticMeshComponent* BodyRoot, const FLinearColor& Flesh, const FLinearColor& Glow)
{
	if (!Owner || !BodyRoot)
	{
		return;
	}
	if (UStaticMesh* Imported = MeshCreature())
	{
		if (Imported != MeshCylinder())
		{
			BodyRoot->SetStaticMesh(Imported);
			BodyRoot->SetRelativeScale3D(FVector(2.2f, 2.2f, 2.2f));
			BodyRoot->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
			// Soft supernatural tint without wiping textures entirely when possible.
			Tint(BodyRoot, Flesh * 0.85f + Glow * 0.15f, 0.75f);
			AddPart(Owner, BodyRoot, TEXT("HauntGlow"), MeshSphere(), FVector(0.0f, 0.0f, 90.0f), FVector(0.35f, 0.35f, 0.35f), Glow);
			return;
		}
	}
	UStaticMesh* Cube = MeshCube();
	UStaticMesh* Cylinder = MeshCylinder();
	UStaticMesh* Sphere = MeshSphere();
	UStaticMesh* Cone = MeshCone();
	if (!Cube || !Cylinder || !Sphere || !Cone)
	{
		return;
	}
	BodyRoot->SetStaticMesh(Cylinder);
	BodyRoot->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.4f));
	Tint(BodyRoot, Flesh);
	AddPart(Owner, BodyRoot, TEXT("Head"), Sphere, FVector(0.0f, 0.0f, 90.0f), FVector(0.55f, 0.55f, 0.55f), Flesh * 1.1f);
	AddPart(Owner, BodyRoot, TEXT("EyeL"), Sphere, FVector(18.0f, -12.0f, 95.0f), FVector(0.12f, 0.12f, 0.12f), Glow);
	AddPart(Owner, BodyRoot, TEXT("EyeR"), Sphere, FVector(18.0f, 12.0f, 95.0f), FVector(0.12f, 0.12f, 0.12f), Glow);
	AddPart(Owner, BodyRoot, TEXT("SpikeA"), Cone, FVector(-10.0f, 0.0f, 130.0f), FVector(0.2f, 0.2f, 0.55f), Flesh * 0.7f);
	AddPart(Owner, BodyRoot, TEXT("SpikeB"), Cone, FVector(-25.0f, 20.0f, 110.0f), FVector(0.15f, 0.15f, 0.45f), Flesh * 0.7f);
	AddPart(Owner, BodyRoot, TEXT("SpikeC"), Cone, FVector(-25.0f, -20.0f, 110.0f), FVector(0.15f, 0.15f, 0.45f), Flesh * 0.7f);
	AddPart(Owner, BodyRoot, TEXT("ArmL"), Cylinder, FVector(0.0f, -40.0f, 40.0f), FVector(0.18f, 0.18f, 0.7f), Flesh * 0.9f, FRotator(0.0f, 0.0f, 35.0f));
	AddPart(Owner, BodyRoot, TEXT("ArmR"), Cylinder, FVector(0.0f, 40.0f, 40.0f), FVector(0.18f, 0.18f, 0.7f), Flesh * 0.9f, FRotator(0.0f, 0.0f, -35.0f));
	AddPart(Owner, BodyRoot, TEXT("Tail"), Cone, FVector(-55.0f, 0.0f, -20.0f), FVector(0.25f, 0.25f, 1.1f), Flesh * 0.9f, FRotator(90.0f, 0.0f, 0.0f));
}

void FCalamityVisualKit::BuildAltar(AActor* Owner, UStaticMeshComponent* BaseRoot, UPointLightComponent*& OutGlowLight)
{
	OutGlowLight = nullptr;
	if (!Owner || !BaseRoot)
	{
		return;
	}
	UStaticMesh* Cube = MeshCube();
	UStaticMesh* Cylinder = MeshCylinder();
	UStaticMesh* Sphere = MeshSphere();
	UStaticMesh* Cone = MeshCone();
	if (!Cube || !Cylinder || !Sphere || !Cone)
	{
		return;
	}

	const FLinearColor Stone(0.35f, 0.32f, 0.3f);
	const FLinearColor Gold(0.95f, 0.75f, 0.25f);
	const FLinearColor Blood(0.55f, 0.05f, 0.08f);

	if (UStaticMesh* AltarMesh = MeshAltarStone())
	{
		BaseRoot->SetStaticMesh(AltarMesh);
		BaseRoot->SetRelativeScale3D(FVector(1.2f, 1.2f, 1.2f));
		BaseRoot->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
		// Keep materials from the imported GLB; gold core marker above.
		AddPart(Owner, BaseRoot, TEXT("Core"), Sphere, FVector(0.0f, 0.0f, 120.0f), FVector(0.35f, 0.35f, 0.35f), Blood);
		AddPart(Owner, BaseRoot, TEXT("Spire"), Cone, FVector(0.0f, 0.0f, 160.0f), FVector(0.22f, 0.22f, 0.4f), Gold);
	}
	else
	{
		BaseRoot->SetRelativeScale3D(FVector(2.4f, 2.4f, 0.45f));
		Tint(BaseRoot, Stone);
		AddPart(Owner, BaseRoot, TEXT("Step"), Cylinder, FVector(0.0f, 0.0f, 60.0f), FVector(0.7f, 0.7f, 0.5f), Stone * 1.15f);
		AddPart(Owner, BaseRoot, TEXT("Pillar"), Cylinder, FVector(0.0f, 0.0f, 140.0f), FVector(0.35f, 0.35f, 1.2f), Stone * 0.85f);
		AddPart(Owner, BaseRoot, TEXT("Cap"), Cube, FVector(0.0f, 0.0f, 220.0f), FVector(0.9f, 0.9f, 0.2f), Gold);
		AddPart(Owner, BaseRoot, TEXT("Core"), Sphere, FVector(0.0f, 0.0f, 280.0f), FVector(0.55f, 0.55f, 0.55f), Blood);
		AddPart(Owner, BaseRoot, TEXT("Spire"), Cone, FVector(0.0f, 0.0f, 340.0f), FVector(0.35f, 0.35f, 0.55f), Gold);
	}

	OutGlowLight = NewObject<UPointLightComponent>(Owner, TEXT("AltarGlow"));
	if (OutGlowLight)
	{
		OutGlowLight->SetupAttachment(BaseRoot);
		OutGlowLight->SetRelativeLocation(FVector(0.0f, 0.0f, 280.0f));
		OutGlowLight->SetIntensity(12000.0f);
		OutGlowLight->SetLightColor(FLinearColor(1.0f, 0.18f, 0.08f));
		OutGlowLight->SetAttenuationRadius(1800.0f);
		OutGlowLight->SetCastShadows(false);
		OutGlowLight->RegisterComponent();
	}
}

void FCalamityVisualKit::BuildCrown(AActor* Owner, USceneComponent* AttachParent, UStaticMeshComponent* CoreMesh)
{
	if (!Owner || !AttachParent || !CoreMesh)
	{
		return;
	}
	UStaticMesh* Cube = MeshCube();
	UStaticMesh* Cylinder = MeshCylinder();
	UStaticMesh* Cone = MeshCone();
	UStaticMesh* Sphere = MeshSphere();
	if (!Cube || !Cylinder || !Cone || !Sphere)
	{
		return;
	}
	const FLinearColor Gold(1.0f, 0.82f, 0.2f);
	const FLinearColor Jewel(0.2f, 0.7f, 1.0f);

	CoreMesh->SetStaticMesh(Cylinder);
	CoreMesh->SetRelativeScale3D(FVector(0.7f, 0.7f, 0.18f));
	Tint(CoreMesh, Gold);

	AddPart(Owner, AttachParent, TEXT("SpikeA"), Cone, FVector(0.0f, 0.0f, 35.0f), FVector(0.18f, 0.18f, 0.45f), Gold);
	AddPart(Owner, AttachParent, TEXT("SpikeB"), Cone, FVector(22.0f, 0.0f, 28.0f), FVector(0.14f, 0.14f, 0.35f), Gold);
	AddPart(Owner, AttachParent, TEXT("SpikeC"), Cone, FVector(-22.0f, 0.0f, 28.0f), FVector(0.14f, 0.14f, 0.35f), Gold);
	AddPart(Owner, AttachParent, TEXT("SpikeD"), Cone, FVector(0.0f, 22.0f, 28.0f), FVector(0.14f, 0.14f, 0.35f), Gold);
	AddPart(Owner, AttachParent, TEXT("SpikeE"), Cone, FVector(0.0f, -22.0f, 28.0f), FVector(0.14f, 0.14f, 0.35f), Gold);
	AddPart(Owner, AttachParent, TEXT("Jewel"), Sphere, FVector(0.0f, 0.0f, 55.0f), FVector(0.2f, 0.2f, 0.2f), Jewel);
}

void FCalamityVisualKit::BuildAmmoCrate(AActor* Owner, UStaticMeshComponent* CoreMesh)
{
	if (!Owner || !CoreMesh)
	{
		return;
	}
	UStaticMesh* Cube = MeshCube();
	if (!Cube)
	{
		return;
	}
	CoreMesh->SetStaticMesh(Cube);
	CoreMesh->SetRelativeScale3D(FVector(0.55f, 0.4f, 0.35f));
	Tint(CoreMesh, FLinearColor(0.45f, 0.32f, 0.12f));
	AddPart(Owner, CoreMesh, TEXT("AmmoStripe"), Cube, FVector(0.0f, 0.0f, 55.0f), FVector(1.05f, 0.15f, 0.12f), FLinearColor(0.9f, 0.75f, 0.1f));
	AddPart(Owner, CoreMesh, TEXT("AmmoLid"), Cube, FVector(0.0f, 0.0f, 45.0f), FVector(1.0f, 1.0f, 0.12f), FLinearColor(0.25f, 0.2f, 0.1f));
}

void FCalamityVisualKit::BuildHealthKit(AActor* Owner, UStaticMeshComponent* CoreMesh)
{
	if (!Owner || !CoreMesh)
	{
		return;
	}
	UStaticMesh* Cube = MeshCube();
	if (!Cube)
	{
		return;
	}
	CoreMesh->SetStaticMesh(Cube);
	CoreMesh->SetRelativeScale3D(FVector(0.4f, 0.3f, 0.25f));
	Tint(CoreMesh, FLinearColor(0.9f, 0.9f, 0.92f));
	AddPart(Owner, CoreMesh, TEXT("CrossH"), Cube, FVector(0.0f, 0.0f, 55.0f), FVector(0.7f, 0.18f, 0.18f), FLinearColor(0.85f, 0.1f, 0.1f));
	AddPart(Owner, CoreMesh, TEXT("CrossV"), Cube, FVector(0.0f, 0.0f, 55.0f), FVector(0.18f, 0.18f, 0.7f), FLinearColor(0.85f, 0.1f, 0.1f));
}

void FCalamityVisualKit::BuildAwakeningTotem(AActor* Owner, UStaticMeshComponent* CoreMesh, bool bHumanMark, UPointLightComponent*& OutGlowLight)
{
	OutGlowLight = nullptr;
	if (!Owner || !CoreMesh)
	{
		return;
	}
	UStaticMesh* Cylinder = MeshCylinder();
	UStaticMesh* Cone = MeshCone();
	UStaticMesh* Sphere = MeshSphere();
	if (!Cylinder || !Cone || !Sphere)
	{
		return;
	}
	const FLinearColor Base = bHumanMark ? FLinearColor(0.2f, 0.45f, 0.95f) : FLinearColor(0.55f, 0.2f, 0.95f);
	CoreMesh->SetStaticMesh(Cylinder);
	CoreMesh->SetRelativeScale3D(FVector(0.55f, 0.55f, 1.4f));
	Tint(CoreMesh, Base * 0.5f);
	AddPart(Owner, CoreMesh, TEXT("TotemCap"), Cone, FVector(0.0f, 0.0f, 70.0f), FVector(0.9f, 0.9f, 0.7f), Base);
	AddPart(Owner, CoreMesh, TEXT("TotemOrb"), Sphere, FVector(0.0f, 0.0f, 95.0f), FVector(0.45f, 0.45f, 0.45f), Base * 1.4f);

	OutGlowLight = NewObject<UPointLightComponent>(Owner, TEXT("TotemGlow"));
	if (OutGlowLight)
	{
		OutGlowLight->SetupAttachment(CoreMesh);
		OutGlowLight->SetRelativeLocation(FVector(0.0f, 0.0f, 95.0f));
		OutGlowLight->SetIntensity(4500.0f);
		OutGlowLight->SetLightColor(Base);
		OutGlowLight->SetAttenuationRadius(700.0f);
		OutGlowLight->SetCastShadows(false);
		OutGlowLight->RegisterComponent();
	}
}

void FCalamityVisualKit::FaceLabelToViewer(UTextRenderComponent* Label, const FVector& ViewerLocation)
{
	if (!Label)
	{
		return;
	}
	// TextRender faces +X; yaw 180 so glyphs read correctly toward the viewer.
	Label->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
	const FVector ToView = ViewerLocation - Label->GetComponentLocation();
	Label->SetWorldRotation(FRotator(0.0f, ToView.Rotation().Yaw + 180.0f, 0.0f));
}

AStaticMeshActor* FCalamityVisualKit::SpawnMesh(
	UWorld* World,
	UStaticMesh* Mesh,
	const FVector& Location,
	const FVector& Scale,
	const FLinearColor& Color,
	const FRotator& Rotation,
	const FName& Tag,
	bool bCollision)
{
	if (!World || !Mesh)
	{
		return nullptr;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Location, Rotation, Params);
	if (!Actor)
	{
		return nullptr;
	}
	if (Tag != NAME_None)
	{
		Actor->Tags.AddUnique(Tag);
	}
	Actor->SetReplicates(false);
	if (UStaticMeshComponent* MeshComponent = Actor->GetStaticMeshComponent())
	{
		MeshComponent->SetMobility(EComponentMobility::Movable);
		MeshComponent->SetStaticMesh(Mesh);
		MeshComponent->SetCollisionEnabled(bCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
		if (bCollision)
		{
			MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
			MeshComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
		}
		// Skip tint for near-white so imported textured meshes keep materials.
		if (!(Color.R > 0.99f && Color.G > 0.99f && Color.B > 0.99f))
		{
			Tint(MeshComponent, Color);
		}
	}
	Actor->SetActorScale3D(Scale);
	return Actor;
}

void FCalamityVisualKit::SpawnHouse(
	UWorld* World,
	const FVector& Origin,
	const FVector& Footprint,
	float WallHeight,
	const FLinearColor& WallColor,
	const FLinearColor& RoofColor,
	const FName& Tag)
{
	UStaticMesh* Cube = MeshCube();
	UStaticMesh* Cone = MeshCone();
	if (!World || !Cube || !Cone)
	{
		return;
	}
	const float W = Footprint.X;
	const float D = Footprint.Y;
	const float H = WallHeight;
	const float Thickness = 20.0f;

	// Floor slab
	SpawnMesh(World, Cube, Origin + FVector(0.0f, 0.0f, 5.0f), FVector(W / 100.0f, D / 100.0f, 0.12f), WallColor * 0.7f, FRotator::ZeroRotator, Tag);
	// Four walls (leave a door gap on +X by using two short segments)
	SpawnMesh(World, Cube, Origin + FVector(-W * 0.5f, 0.0f, H * 0.5f), FVector(Thickness / 100.0f, D / 100.0f, H / 100.0f), WallColor, FRotator::ZeroRotator, Tag);
	SpawnMesh(World, Cube, Origin + FVector(W * 0.5f, -D * 0.28f, H * 0.5f), FVector(Thickness / 100.0f, D * 0.35f / 100.0f, H / 100.0f), WallColor, FRotator::ZeroRotator, Tag);
	SpawnMesh(World, Cube, Origin + FVector(W * 0.5f, D * 0.28f, H * 0.5f), FVector(Thickness / 100.0f, D * 0.35f / 100.0f, H / 100.0f), WallColor, FRotator::ZeroRotator, Tag);
	SpawnMesh(World, Cube, Origin + FVector(0.0f, -D * 0.5f, H * 0.5f), FVector(W / 100.0f, Thickness / 100.0f, H / 100.0f), WallColor, FRotator::ZeroRotator, Tag);
	SpawnMesh(World, Cube, Origin + FVector(0.0f, D * 0.5f, H * 0.5f), FVector(W / 100.0f, Thickness / 100.0f, H / 100.0f), WallColor, FRotator::ZeroRotator, Tag);
	// Roof
	SpawnMesh(World, Cone, Origin + FVector(0.0f, 0.0f, H + 80.0f), FVector(W / 70.0f, D / 70.0f, 1.6f), RoofColor, FRotator::ZeroRotator, Tag, false);
}

void FCalamityVisualKit::SpawnRuinedWall(UWorld* World, const FVector& Location, float Length, float Height, float Yaw, const FLinearColor& Color, const FName& Tag)
{
	UStaticMesh* Cube = MeshCube();
	if (!Cube)
	{
		return;
	}
	SpawnMesh(World, Cube, Location, FVector(Length / 100.0f, 0.35f, Height / 100.0f), Color, FRotator(0.0f, Yaw, 0.0f), Tag);
	SpawnMesh(World, Cube, Location + FRotator(0.0f, Yaw, 0.0f).RotateVector(FVector(Length * 0.2f, 0.0f, Height * 0.35f)), FVector(Length * 0.35f / 100.0f, 0.35f, Height * 0.55f / 100.0f), Color * 0.85f, FRotator(0.0f, Yaw, 0.0f), Tag);
}
