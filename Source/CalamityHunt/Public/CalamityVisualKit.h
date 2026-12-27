// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#pragma once

#include "CoreMinimal.h"

class AActor;
class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;
class UPointLightComponent;
class UWorld;
class AStaticMeshActor;
class USkeletalMesh;

/** Runtime visual helpers: assemble readable models from engine BasicShapes + tinted materials. */
struct FCalamityVisualKit
{
	static UStaticMesh* MeshCube();
	static UStaticMesh* MeshCylinder();
	static UStaticMesh* MeshSphere();
	static UStaticMesh* MeshCone();
	static UStaticMesh* LoadImportedMesh(const TCHAR* ContentPath);
	static UStaticMesh* MeshRifle();
	static UStaticMesh* MeshCrate();
	static UStaticMesh* MeshAmmoBox();
	static UStaticMesh* MeshBarrel();
	static UStaticMesh* MeshTree();
	static UStaticMesh* MeshWallHigh();
	static UStaticMesh* MeshWallLow();
	static UStaticMesh* MeshCreature();
	static USkeletalMesh* SkelHunter(int32 Variant = 0);
	static UStaticMesh* MeshHunter(int32 Variant = 0);
	static UStaticMesh* MeshBuilding(int32 Variant = 0);
	static UStaticMesh* MeshCastleTower();
	static UStaticMesh* MeshKayKitProp(const TCHAR* AssetName);
	static UStaticMesh* MeshHorrorProp(const TCHAR* AssetName);
	static UStaticMesh* MeshRealisticProp(const TCHAR* AssetName);
	static UStaticMesh* MeshRealisticTree();
	static UStaticMesh* MeshBonePile();
	static UStaticMesh* MeshHumanSkull();
	static UStaticMesh* MeshAltarStone();
	static UStaticMesh* MeshCoffin();
	static UStaticMesh* MeshGrave();
	static UStaticMesh* MeshCrypt();
	static UStaticMesh* MeshHorrorFence();
	static UStaticMesh* MeshHorrorPine();
	static USkeletalMesh* SkelHorrorCreature(int32 Variant = 0);
	static UStaticMesh* MeshBlaster();

	static void Tint(UStaticMeshComponent* Mesh, const FLinearColor& Color, float Roughness = 0.55f);
	static UStaticMeshComponent* AddPart(
		AActor* Owner,
		USceneComponent* AttachParent,
		const FName& Name,
		UStaticMesh* Mesh,
		const FVector& RelativeLocation,
		const FVector& RelativeScale,
		const FLinearColor& Color,
		const FRotator& RelativeRotation = FRotator::ZeroRotator,
		bool bCastShadow = true);

	static void SetPartVisibility(UStaticMeshComponent* Mesh, bool bOwnerNoSee, bool bOnlyOwnerSee);

	/** Third-person hunter body attached under Capsule/body root. */
	static void BuildHunterBody(AActor* Owner, UStaticMeshComponent* BodyRoot, const FLinearColor& Suit, const FLinearColor& Accent, bool bOwnerNoSee, int32 Variant = 0);

	/** First-person rifle under the camera; BodyRoot may be the old placeholder weapon component. */
	static void BuildFirstPersonRifle(AActor* Owner, USceneComponent* Camera, UStaticMeshComponent* WeaponRoot, UPointLightComponent*& OutMuzzleLight);

	/** Third-person rifle hanging at the hip/hand for bots and other players. */
	static void BuildThirdPersonRifle(AActor* Owner, USceneComponent* AttachParent, const FLinearColor& Metal);

	/** Spiky supernatural creature silhouette. */
	static void BuildCreatureBody(AActor* Owner, UStaticMeshComponent* BodyRoot, const FLinearColor& Flesh, const FLinearColor& Glow);

	/** Layered altar pedestal with glowing core. */
	static void BuildAltar(AActor* Owner, UStaticMeshComponent* BaseRoot, UPointLightComponent*& OutGlowLight);

	/** Crown / 皇印 pickup: ring + spikes. */
	static void BuildCrown(AActor* Owner, USceneComponent* AttachParent, UStaticMeshComponent* CoreMesh);

	/** Ammo crate with straps. */
	static void BuildAmmoCrate(AActor* Owner, UStaticMeshComponent* CoreMesh);

	/** Health medkit. */
	static void BuildHealthKit(AActor* Owner, UStaticMeshComponent* CoreMesh);

	/** Awakening totem (human/ghost). */
	static void BuildAwakeningTotem(AActor* Owner, UStaticMeshComponent* CoreMesh, bool bHumanMark, UPointLightComponent*& OutGlowLight);

	/** Billboard text so glyphs are not mirrored. */
	static void FaceLabelToViewer(UTextRenderComponent* Label, const FVector& ViewerLocation);

	static AStaticMeshActor* SpawnMesh(
		UWorld* World,
		UStaticMesh* Mesh,
		const FVector& Location,
		const FVector& Scale,
		const FLinearColor& Color,
		const FRotator& Rotation = FRotator::ZeroRotator,
		const FName& Tag = NAME_None,
		bool bCollision = true);

	static void SpawnHouse(
		UWorld* World,
		const FVector& Origin,
		const FVector& Footprint,
		float WallHeight,
		const FLinearColor& WallColor,
		const FLinearColor& RoofColor,
		const FName& Tag);

	static void SpawnRuinedWall(UWorld* World, const FVector& Location, float Length, float Height, float Yaw, const FLinearColor& Color, const FName& Tag);
};
