// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityGrayboxArena.h"
#include "CalamityAltar.h"
#include "CalamityAmmoPickup.h"
#include "CalamityAwakeningSource.h"
#include "CalamityBloodMoonZone.h"
#include "CalamityCreatureSpawner.h"
#include "CalamityGameMode.h"
#include "CalamityHealthPickup.h"
#include "CalamityHunterBot.h"
#include "CalamityVisualKit.h"
#include "Components/PointLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/PointLight.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

const FName ACalamityGrayboxArena::GrayboxTag(TEXT("CalamityGraybox"));

ACalamityGrayboxArena::ACalamityGrayboxArena()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    bAlwaysRelevant = true;
    SetReplicateMovement(false);
}

FVector ACalamityGrayboxArena::GetAltarLocation()
{
    return FVector(0.0f, 0.0f, 60.0f);
}

void ACalamityGrayboxArena::BeginPlay()
{
    Super::BeginPlay();
    BuildLocalPlaySpace();
    if (HasAuthority())
    {
        SpawnGameplayActors();
    }
}

void ACalamityGrayboxArena::EnsurePlayableWorld(UWorld* World, ACalamityGameMode* GameMode, bool bSpawnGameplayActors)
{
    if (!World)
    {
        return;
    }

    ACalamityGrayboxArena* Arena = nullptr;
    for (TActorIterator<ACalamityGrayboxArena> It(World); It; ++It)
    {
        Arena = *It;
        break;
    }

    if (!Arena && World->GetNetMode() != NM_Client)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        Arena = World->SpawnActor<ACalamityGrayboxArena>(ACalamityGrayboxArena::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
    }

    if (Arena)
    {
        Arena->BuildLocalPlaySpace();
        if (bSpawnGameplayActors && Arena->HasAuthority())
        {
            Arena->SpawnGameplayActors();
        }
    }
    else
    {
        BuildLocalPlaySpaceForWorld(World);
    }

    if (GameMode)
    {
        GameMode->CrownAltarLocation = GetAltarLocation();
    }
}

static UStaticMesh* LoadBasicMesh(const TCHAR* Path)
{
    return LoadObject<UStaticMesh>(nullptr, Path);
}

static AStaticMeshActor* SpawnGrayboxMesh(UWorld* World, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator)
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

    Actor->Tags.AddUnique(ACalamityGrayboxArena::GrayboxTag);
    Actor->SetReplicates(false);
    if (UStaticMeshComponent* MeshComponent = Actor->GetStaticMeshComponent())
    {
        MeshComponent->SetMobility(EComponentMobility::Movable);
        MeshComponent->SetStaticMesh(Mesh);
        MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
        MeshComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    }
    Actor->SetActorScale3D(Scale);
    return Actor;
}

static void TintGrayboxMesh(AStaticMeshActor* Actor, const FLinearColor& Color)
{
    if (!Actor || !Actor->GetStaticMeshComponent())
    {
        return;
    }
    UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (!Base)
    {
        return;
    }
    if (UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Base, Actor))
    {
        MID->SetVectorParameterValue(TEXT("Color"), Color);
        Actor->GetStaticMeshComponent()->SetMaterial(0, MID);
    }
}

static AStaticMeshActor* SpawnColoredMesh(UWorld* World, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale, const FLinearColor& Color, const FRotator& Rotation = FRotator::ZeroRotator)
{
    AStaticMeshActor* Actor = SpawnGrayboxMesh(World, Mesh, Location, Scale, Rotation);
    TintGrayboxMesh(Actor, Color);
    return Actor;
}

void ACalamityGrayboxArena::BuildLocalPlaySpaceForWorld(UWorld* World)
{
	if (!World)
	{
		return;
	}

	const FName VisualTag(TEXT("CalamityArenaVisualV13"));
	TArray<AActor*> ExistingVisuals;
	UGameplayStatics::GetAllActorsWithTag(World, VisualTag, ExistingVisuals);
	if (ExistingVisuals.Num() > 0)
	{
		return;
	}

	TArray<AActor*> Existing;
	UGameplayStatics::GetAllActorsWithTag(World, GrayboxTag, Existing);
	for (AActor* Actor : Existing)
	{
		if (Actor && Actor->IsA<AStaticMeshActor>())
		{
			Actor->Destroy();
		}
	}
	TArray<AActor*> OldLandmarks;
	UGameplayStatics::GetAllActorsWithTag(World, FName(TEXT("CalamityGrayboxLandmark")), OldLandmarks);
	for (AActor* Actor : OldLandmarks)
	{
		if (Actor)
		{
			Actor->Destroy();
		}
	}

	UStaticMesh* CubeMesh = LoadBasicMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* CylinderMesh = LoadBasicMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UStaticMesh* ConeMesh = LoadBasicMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
	UStaticMesh* SphereMesh = LoadBasicMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

	const FLinearColor Ground(0.12f, 0.14f, 0.11f);
	const FLinearColor Plaza(0.22f, 0.2f, 0.18f);
	const FLinearColor WallStone(0.38f, 0.28f, 0.2f);
	const FLinearColor Pillar(0.25f, 0.4f, 0.7f);
	const FLinearColor Hut(0.32f, 0.42f, 0.3f);
	const FLinearColor Roof(0.45f, 0.18f, 0.12f);
	const FLinearColor Tower(0.55f, 0.2f, 0.18f);
	const FLinearColor Accent(0.75f, 0.55f, 0.15f);

	auto TagAll = [&](AStaticMeshActor* A)
	{
		if (A)
		{
			A->Tags.AddUnique(GrayboxTag);
			A->Tags.AddUnique(VisualTag);
		}
	};

	TagAll(FCalamityVisualKit::SpawnMesh(World, CubeMesh, FVector(0.0f, 0.0f, -50.0f), FVector(160.0f, 160.0f, 1.0f), Ground));
	const float WallDistance = 7900.0f;
	TagAll(FCalamityVisualKit::SpawnMesh(World, CubeMesh, FVector(WallDistance, 0.0f, 250.0f), FVector(1.0f, 160.0f, 6.0f), WallStone * 0.7f));
	TagAll(FCalamityVisualKit::SpawnMesh(World, CubeMesh, FVector(-WallDistance, 0.0f, 250.0f), FVector(1.0f, 160.0f, 6.0f), WallStone * 0.7f));
	TagAll(FCalamityVisualKit::SpawnMesh(World, CubeMesh, FVector(0.0f, WallDistance, 250.0f), FVector(160.0f, 1.0f, 6.0f), WallStone * 0.7f));
	TagAll(FCalamityVisualKit::SpawnMesh(World, CubeMesh, FVector(0.0f, -WallDistance, 250.0f), FVector(160.0f, 1.0f, 6.0f), WallStone * 0.7f));

	TagAll(FCalamityVisualKit::SpawnMesh(World, CylinderMesh, FVector(0.0f, 0.0f, 5.0f), FVector(18.0f, 18.0f, 0.12f), Plaza, FRotator::ZeroRotator, NAME_None, false));
	TagAll(FCalamityVisualKit::SpawnMesh(World, CylinderMesh, FVector(0.0f, 0.0f, 8.0f), FVector(10.0f, 10.0f, 0.1f), Accent * 0.35f, FRotator::ZeroRotator, NAME_None, false));
	TagAll(FCalamityVisualKit::SpawnMesh(World, CylinderMesh, FVector(0.0f, 0.0f, 12.0f), FVector(4.0f, 4.0f, 0.15f), Accent * 0.7f, FRotator::ZeroRotator, NAME_None, false));

	// Near-field perimeter dressing with castle wall segments (outer cube walls remain for play bounds).
	{
		UStaticMesh* PerimeterWall = FCalamityVisualKit::MeshWallHigh();
		UStaticMesh* Corner = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Environment/Castle_WallCorner.Castle_WallCorner"));
		if (PerimeterWall)
		{
			const float Ring = 3600.0f;
			for (int32 i = -2; i <= 2; ++i)
			{
				const float Y = i * 700.0f;
				TagAll(FCalamityVisualKit::SpawnMesh(World, PerimeterWall, FVector(Ring, Y, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White, FRotator(0.0f, 90.0f, 0.0f)));
				TagAll(FCalamityVisualKit::SpawnMesh(World, PerimeterWall, FVector(-Ring, Y, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White, FRotator(0.0f, 90.0f, 0.0f)));
				TagAll(FCalamityVisualKit::SpawnMesh(World, PerimeterWall, FVector(Y, Ring, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White));
				TagAll(FCalamityVisualKit::SpawnMesh(World, PerimeterWall, FVector(Y, -Ring, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White));
			}
		}
		if (Corner)
		{
			const float C = 3600.0f;
			TagAll(FCalamityVisualKit::SpawnMesh(World, Corner, FVector(C, C, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, Corner, FVector(-C, C, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White, FRotator(0.0f, 90.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, Corner, FVector(-C, -C, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White, FRotator(0.0f, 180.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, Corner, FVector(C, -C, 0.0f), FVector(5.0f, 5.0f, 6.0f), FLinearColor::White, FRotator(0.0f, -90.0f, 0.0f)));
		}
	}

	// Imported CC0 props (Poly Haven / Kenney) when available.
	if (UStaticMesh* Crate = FCalamityVisualKit::MeshCrate())
	{
		const FVector CrateSpots[] = {
			FVector(-200.0f, 300.0f, 50.0f), FVector(250.0f, 650.0f, 50.0f), FVector(1700.0f, 500.0f, 50.0f),
			FVector(-1500.0f, 600.0f, 50.0f), FVector(400.0f, -300.0f, 50.0f), FVector(900.0f, 1600.0f, 50.0f)
		};
		for (const FVector& C : CrateSpots)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, Crate, C, FVector(1.2f, 1.2f, 1.2f), FLinearColor::White));
		}
	}
	if (UStaticMesh* Barrel = FCalamityVisualKit::MeshBarrel())
	{
		const FVector BarrelSpots[] = {
			FVector(600.0f, -200.0f, 55.0f), FVector(-800.0f, 400.0f, 55.0f), FVector(1200.0f, 800.0f, 55.0f),
			FVector(-1100.0f, -700.0f, 55.0f)
		};
		for (const FVector& B : BarrelSpots)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, Barrel, B, FVector(1.0f, 1.0f, 1.0f), FLinearColor::White));
		}
	}
	if (UStaticMesh* Tree = FCalamityVisualKit::MeshTree())
	{
		const FVector TreeSpots[] = {
			FVector(1800.0f, 2200.0f, 0.0f), FVector(-2000.0f, 1800.0f, 0.0f), FVector(2100.0f, -1900.0f, 0.0f),
			FVector(-1700.0f, -2100.0f, 0.0f), FVector(0.0f, 2500.0f, 0.0f)
		};
		for (const FVector& TLoc : TreeSpots)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, Tree, TLoc, FVector(0.6f, 0.6f, 0.6f), FLinearColor::White));
		}
	}
	if (UStaticMesh* Wall = FCalamityVisualKit::MeshWallLow())
	{
		TagAll(FCalamityVisualKit::SpawnMesh(World, Wall, FVector(1000.0f, 200.0f, 0.0f), FVector(2.0f, 2.0f, 2.0f), FLinearColor::White, FRotator(0.0f, 20.0f, 0.0f)));
		TagAll(FCalamityVisualKit::SpawnMesh(World, Wall, FVector(-1000.0f, -300.0f, 0.0f), FVector(2.0f, 2.0f, 2.0f), FLinearColor::White, FRotator(0.0f, -35.0f, 0.0f)));
	}
	// GitHub / Kenney buildings placed along the west spawn view (facing +X toward the altar).
	{
		const FVector BuildingSpots[] = {
			FVector(-900.0f, 1500.0f, 0.0f), FVector(-500.0f, -1500.0f, 0.0f), FVector(0.0f, 1700.0f, 0.0f),
			FVector(600.0f, -1500.0f, 0.0f), FVector(1100.0f, 900.0f, 0.0f), FVector(-700.0f, -200.0f, 0.0f)
		};
		for (int32 i = 0; i < UE_ARRAY_COUNT(BuildingSpots); ++i)
		{
			if (UStaticMesh* B = FCalamityVisualKit::MeshBuilding(i))
			{
				TagAll(FCalamityVisualKit::SpawnMesh(World, B, BuildingSpots[i], FVector(140.0f, 140.0f, 140.0f), FLinearColor::White, FRotator(0.0f, i * 35.0f, 90.0f)));
			}
		}
		if (UStaticMesh* CastleTowerMesh = FCalamityVisualKit::MeshCastleTower())
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, CastleTowerMesh, FVector(-700.0f, 1800.0f, 0.0f), FVector(3.5f, 3.5f, 4.5f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CastleTowerMesh, FVector(-1300.0f, -1100.0f, 0.0f), FVector(5.0f, 5.0f, 5.0f), FLinearColor::White, FRotator(0.0f, 45.0f, 0.0f)));
		}
		if (UStaticMesh* Fence = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Environment/Survival_Fence.Survival_Fence")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, Fence, FVector(-1700.0f, 100.0f, 0.0f), FVector(4.0f, 4.0f, 4.0f), FLinearColor::White, FRotator(0.0f, 90.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, Fence, FVector(-1400.0f, 500.0f, 0.0f), FVector(4.0f, 4.0f, 4.0f), FLinearColor::White));
		}
		if (UStaticMesh* Tent = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Environment/Survival_Tent.Survival_Tent")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, Tent, FVector(-1000.0f, 200.0f, 0.0f), FVector(3.5f, 3.5f, 3.5f), FLinearColor::White));
		}
		if (UStaticMesh* Cart = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Environment/Fantasy_Cart.Fantasy_Cart")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, Cart, FVector(-800.0f, -150.0f, 0.0f), FVector(3.0f, 3.0f, 3.0f), FLinearColor::White, FRotator(0.0f, 20.0f, 0.0f)));
		}
		if (UStaticMesh* TreeA = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Environment/Fantasy_Tree.Fantasy_Tree")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, TreeA, FVector(-1900.0f, 1100.0f, 0.0f), FVector(4.0f, 4.0f, 4.0f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, TreeA, FVector(-700.0f, -900.0f, 0.0f), FVector(3.5f, 3.5f, 3.5f), FLinearColor::White));
		}
		if (UStaticMesh* KayBarrel = FCalamityVisualKit::MeshKayKitProp(TEXT("barrel_large_KayKit")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, KayBarrel, FVector(-1750.0f, 1450.0f, 0.0f), FVector(0.75f, 0.75f, 0.75f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, KayBarrel, FVector(-1650.0f, -1350.0f, 0.0f), FVector(0.7f, 0.7f, 0.7f), FLinearColor::White));
		}
		if (UStaticMesh* KayTable = FCalamityVisualKit::MeshKayKitProp(TEXT("table_small_KayKit")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, KayTable, FVector(-1100.0f, -50.0f, 0.0f), FVector(2.5f, 2.5f, 2.5f), FLinearColor::White));
		}
		if (UStaticMesh* KayChair = FCalamityVisualKit::MeshKayKitProp(TEXT("chair_KayKit")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, KayChair, FVector(-1050.0f, 40.0f, 0.0f), FVector(2.5f, 2.5f, 2.5f), FLinearColor::White, FRotator(0.0f, 180.0f, 0.0f)));
		}
		if (UStaticMesh* KayTorch = FCalamityVisualKit::MeshKayKitProp(TEXT("torch_mounted_KayKit")))
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, KayTorch, FVector(-1750.0f, 400.0f, 120.0f), FVector(2.0f, 2.0f, 2.0f), FLinearColor::White));
		}
	}


	// Cover: prefer castle / KayKit / Kenney walls over gray cubes.
	{
		UStaticMesh* CoverWall = FCalamityVisualKit::MeshWallHigh();
		UStaticMesh* CoverLow = FCalamityVisualKit::MeshWallLow();
		UStaticMesh* CoverPillar = FCalamityVisualKit::MeshKayKitProp(TEXT("pillar_KayKit"));
		if (!CoverPillar)
		{
			CoverPillar = CylinderMesh;
		}
		if (CoverWall)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(700.0f, 450.0f, 0.0f), FVector(4.0f, 4.0f, 4.0f), FLinearColor::White, FRotator(0.0f, 25.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(-500.0f, -650.0f, 0.0f), FVector(4.0f, 4.0f, 4.0f), FLinearColor::White, FRotator(0.0f, -40.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(450.0f, -900.0f, 0.0f), FVector(2.2f, 2.2f, 2.2f), FLinearColor::White, FRotator(0.0f, 90.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(1300.0f, 0.0f, 0.0f), FVector(3.5f, 3.5f, 3.5f), FLinearColor::White, FRotator(0.0f, 90.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(0.0f, 1400.0f, 0.0f), FVector(3.5f, 3.5f, 3.5f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(0.0f, -1400.0f, 0.0f), FVector(3.5f, 3.5f, 3.5f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(-900.0f, 1100.0f, 0.0f), FVector(3.0f, 3.0f, 3.0f), FLinearColor::White, FRotator(0.0f, 45.0f, 0.0f)));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverWall, FVector(-900.0f, -1100.0f, 0.0f), FVector(3.0f, 3.0f, 3.0f), FLinearColor::White, FRotator(0.0f, -45.0f, 0.0f)));
		}
		else if (CoverLow)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverLow, FVector(700.0f, 450.0f, 0.0f), FVector(3.0f, 3.0f, 3.0f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CoverLow, FVector(-500.0f, -650.0f, 0.0f), FVector(3.0f, 3.0f, 3.0f), FLinearColor::White));
		}
		TagAll(FCalamityVisualKit::SpawnMesh(World, CoverPillar, FVector(-350.0f, 850.0f, 0.0f), FVector(3.0f, 3.0f, 3.0f), FLinearColor::White));

		// V8: no giant gray cylinders. Sparse streetlights only.
		UStaticMesh* Street = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Props/streetlight_KayKitCity.streetlight_KayKitCity"));
		const FVector Lights[] = {
			FVector(1800.0f, 1800.0f, 0.0f), FVector(-1800.0f, 1800.0f, 0.0f),
			FVector(1800.0f, -1800.0f, 0.0f), FVector(-1800.0f, -1800.0f, 0.0f)
		};
		for (const FVector& P : Lights)
		{
			if (Street)
			{
				TagAll(FCalamityVisualKit::SpawnMesh(World, Street, P, FVector(320.0f, 320.0f, 320.0f), FLinearColor::White, FRotator(0.0f, 0.0f, 90.0f)));
			}
		}
	}

	// Gray SpawnHouse cubes removed (V7). Prefer imported MeshBuilding / KayKit city bits.
	{
		const FVector ExtraBuildingSpots[] = {
			FVector(2600.0f, 1400.0f, 0.0f), FVector(-2700.0f, -1500.0f, 0.0f),
			FVector(1600.0f, -2900.0f, 0.0f), FVector(-1900.0f, 2900.0f, 0.0f),
			FVector(4200.0f, 800.0f, 0.0f), FVector(-4200.0f, -900.0f, 0.0f),
			FVector(3000.0f, -800.0f, 0.0f), FVector(-3200.0f, 900.0f, 0.0f)
		};
		for (int32 i = 0; i < UE_ARRAY_COUNT(ExtraBuildingSpots); ++i)
		{
			if (UStaticMesh* B = FCalamityVisualKit::MeshBuilding(i + 3))
			{
				TagAll(FCalamityVisualKit::SpawnMesh(World, B, ExtraBuildingSpots[i], FVector(140.0f, 140.0f, 140.0f), FLinearColor::White, FRotator(0.0f, i * 40.0f, 90.0f)));
			}
		}
		// KayKit city / medieval building variants if present.
		const TCHAR* CityNames[] = {
			TEXT("building_home_A_KayKitHex"), TEXT("building_home_B_KayKitHex"), TEXT("building_tavern_KayKitHex"),
			TEXT("building_church_KayKitHex"), TEXT("building_barracks_KayKitHex"), TEXT("building_blacksmith_KayKitHex"),
			TEXT("building_market_KayKitHex"), TEXT("building_castle_KayKitHex")
		};
		const FVector CitySpots[] = {
			FVector(800.0f, 2200.0f, 0.0f), FVector(-800.0f, -2200.0f, 0.0f),
			FVector(2200.0f, -400.0f, 0.0f), FVector(-3000.0f, 1700.0f, 0.0f),
			FVector(1500.0f, 2800.0f, 0.0f), FVector(-1600.0f, -2600.0f, 0.0f),
			FVector(500.0f, -2500.0f, 0.0f), FVector(-500.0f, 2500.0f, 0.0f)
		};
		for (int32 i = 0; i < UE_ARRAY_COUNT(CityNames); ++i)
		{
			if (UStaticMesh* C = FCalamityVisualKit::LoadImportedMesh(*FString::Printf(TEXT("/Game/Imported/Environment/%s.%s"), CityNames[i], CityNames[i])))
			{
				TagAll(FCalamityVisualKit::SpawnMesh(World, C, CitySpots[i], FVector(160.0f, 160.0f, 160.0f), FLinearColor::White, FRotator(0.0f, i * 25.0f, 90.0f)));
			}
		}
	}

	{
		UStaticMesh* TowerMesh = FCalamityVisualKit::MeshCastleTower();
		if (TowerMesh)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, TowerMesh, FVector(3400.0f, -2600.0f, 0.0f), FVector(8.0f, 8.0f, 10.0f), FLinearColor::White));
			TagAll(FCalamityVisualKit::SpawnMesh(World, TowerMesh, FVector(-3400.0f, 2600.0f, 0.0f), FVector(8.0f, 8.0f, 10.0f), FLinearColor::White, FRotator(0.0f, 45.0f, 0.0f)));
		}
		else
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, CubeMesh, FVector(3400.0f, -2600.0f, 450.0f), FVector(3.0f, 3.0f, 9.0f), Tower));
			TagAll(FCalamityVisualKit::SpawnMesh(World, ConeMesh, FVector(3400.0f, -2600.0f, 1000.0f), FVector(4.5f, 4.5f, 2.0f), Accent, FRotator::ZeroRotator, NAME_None, false));
			TagAll(FCalamityVisualKit::SpawnMesh(World, CubeMesh, FVector(-3400.0f, 2600.0f, 450.0f), FVector(3.0f, 3.0f, 9.0f), Tower));
			TagAll(FCalamityVisualKit::SpawnMesh(World, ConeMesh, FVector(-3400.0f, 2600.0f, 1000.0f), FVector(4.5f, 4.5f, 2.0f), Accent, FRotator::ZeroRotator, NAME_None, false));
		}
	}

	// Skip gray ruined-wall cubes; cover walls already use Castle/KayKit meshes.


	{
		UStaticMesh* RealCrate = FCalamityVisualKit::MeshCrate();
		UStaticMesh* RealBarrel = FCalamityVisualKit::MeshBarrel();
		const FVector Crates[] = {
			FVector(-200.0f, 300.0f, 50.0f), FVector(250.0f, 650.0f, 50.0f), FVector(-1500.0f, 600.0f, 50.0f),
			FVector(-1700.0f, -500.0f, 50.0f), FVector(1700.0f, 500.0f, 50.0f), FVector(400.0f, -300.0f, 50.0f),
			FVector(-600.0f, -1500.0f, 50.0f), FVector(2000.0f, -900.0f, 50.0f), FVector(900.0f, 1600.0f, 50.0f),
			FVector(-1500.0f, 1100.0f, 50.0f), FVector(1100.0f, -1700.0f, 50.0f), FVector(-800.0f, 1900.0f, 50.0f)
		};
		int32 Ci = 0;
		for (const FVector& C : Crates)
		{
			UStaticMesh* Prop = ((Ci++ % 2) == 0 && RealCrate) ? RealCrate : (RealBarrel ? RealBarrel : CubeMesh);
			const FVector Scale = (Prop == RealBarrel) ? FVector(0.7f, 0.7f, 0.7f) : FVector(1.2f, 1.2f, 1.2f);
			TagAll(FCalamityVisualKit::SpawnMesh(World, Prop, C, Scale, FLinearColor::White));
			if (RealCrate && Prop == RealCrate)
			{
				TagAll(FCalamityVisualKit::SpawnMesh(World, RealCrate, C + FVector(0.0f, 0.0f, 110.0f), FVector(1.1f, 1.1f, 1.1f), FLinearColor::White));
			}
		}
	}

	const FVector Lanterns[] = {
		FVector(600.0f, 600.0f, 0.0f), FVector(-600.0f, 600.0f, 0.0f),
		FVector(600.0f, -600.0f, 0.0f), FVector(-600.0f, -600.0f, 0.0f),
		FVector(2000.0f, 0.0f, 0.0f), FVector(-2000.0f, 0.0f, 0.0f)
	};
	UStaticMesh* LampPole = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Props/streetlight_KayKitCity.streetlight_KayKitCity"));
	if (!LampPole)
	{
		LampPole = FCalamityVisualKit::MeshKayKitProp(TEXT("pillar_KayKit"));
	}
	UStaticMesh* LampTorch = FCalamityVisualKit::MeshKayKitProp(TEXT("torch_mounted_KayKit"));
	for (const FVector& L : Lanterns)
	{
		if (LampPole)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, LampPole, L, FVector(320.0f, 320.0f, 320.0f), FLinearColor::White, FRotator(0.0f, 0.0f, 90.0f)));
		}
		else
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, CylinderMesh, L + FVector(0.0f, 0.0f, 150.0f), FVector(0.25f, 0.25f, 3.0f), FLinearColor(0.15f, 0.12f, 0.1f)));
		}
		if (LampTorch)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, LampTorch, L + FVector(30.0f, 0.0f, 280.0f), FVector(2.2f, 2.2f, 2.2f), FLinearColor::White));
		}
		else
		{
			TagAll(FCalamityVisualKit::SpawnMesh(World, SphereMesh, L + FVector(0.0f, 0.0f, 320.0f), FVector(0.35f, 0.35f, 0.35f), Accent, FRotator::ZeroRotator, NAME_None, false));
		}
		FActorSpawnParameters LightParams;
		LightParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (APointLight* Lamp = World->SpawnActor<APointLight>(APointLight::StaticClass(), L + FVector(0.0f, 0.0f, 320.0f), FRotator::ZeroRotator, LightParams))
		{
			Lamp->Tags.AddUnique(VisualTag);
			if (UPointLightComponent* LightComp = Cast<UPointLightComponent>(Lamp->GetLightComponent()))
			{
				LightComp->SetIntensity(5000.0f);
				LightComp->SetLightColor(FLinearColor(1.0f, 0.7f, 0.35f));
				LightComp->SetAttenuationRadius(1400.0f);
				LightComp->SetCastShadows(false);
			}
		}
	}

	bool bHasPlayerStart = false;
	for (TActorIterator<APlayerStart> It(World); It; ++It)
	{
		if (It->ActorHasTag(FName(TEXT("CalamityGrayboxStart"))))
		{
			bHasPlayerStart = true;
			break;
		}
	}
	if (!bHasPlayerStart)
	{
		const FVector Starts[] = {
			FVector(-2400.0f, 350.0f, 140.0f),
			FVector(2400.0f, -350.0f, 140.0f),
			FVector(350.0f, -2400.0f, 140.0f),
			FVector(-350.0f, 2400.0f, 140.0f)
		};
		const FRotator Facings[] = {
			FRotator(0.0f, 0.0f, 0.0f),
			FRotator(0.0f, 180.0f, 0.0f),
			FRotator(0.0f, 90.0f, 0.0f),
			FRotator(0.0f, -90.0f, 0.0f)
		};
		for (int32 Index = 0; Index < 4; ++Index)
		{
			FActorSpawnParameters Params;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			if (APlayerStart* Start = World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), Starts[Index], Facings[Index], Params))
			{
				Start->Tags.AddUnique(GrayboxTag);
				Start->Tags.AddUnique(FName(TEXT("CalamityGrayboxStart")));
				Start->Tags.AddUnique(VisualTag);
			}
		}
	}



	// --- Realistic horror dressing (Vinish CC-BY skulls/bones + Poly Haven CC0 dead trees). Cartoon Kenney graveyard kept on disk but not used as the primary look. ---
	{
		const FVector Altar = GetAltarLocation();
		auto PlaceReal = [&](UStaticMesh* Mesh, const FVector& Loc, const FVector& Scale, const FRotator& Rot = FRotator::ZeroRotator)
		{
			if (!Mesh) return;
			TagAll(FCalamityVisualKit::SpawnMesh(World, Mesh, Loc, Scale, FLinearColor::White, Rot));
		};

		if (UStaticMesh* DeadTree = FCalamityVisualKit::MeshRealisticTree())
		{
			const FVector TreeSpots[] = {
				Altar + FVector(1400.0f, 900.0f, 0.0f), Altar + FVector(-1500.0f, 1100.0f, 0.0f),
				Altar + FVector(1600.0f, -1200.0f, 0.0f), Altar + FVector(-1300.0f, -1000.0f, 0.0f),
				Altar + FVector(700.0f, 1800.0f, 0.0f), Altar + FVector(-800.0f, -1700.0f, 0.0f),
				Altar + FVector(2100.0f, 200.0f, 0.0f), Altar + FVector(-2000.0f, -250.0f, 0.0f)
			};
			for (int32 i = 0; i < UE_ARRAY_COUNT(TreeSpots); ++i)
			{
				const float S = 2.5f + (i % 3) * 0.4f;
				PlaceReal(DeadTree, TreeSpots[i], FVector(S, S, S), FRotator(0.0f, i * 40.0f, 0.0f));
			}
		}
		if (UStaticMesh* Stump = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Environment/RealisticHorror/tree_stump_011.tree_stump_011")))
		{
			PlaceReal(Stump, Altar + FVector(450.0f, 350.0f, 0.0f), FVector(1.5f, 1.5f, 1.5f));
			PlaceReal(Stump, Altar + FVector(-500.0f, -280.0f, 0.0f), FVector(1.3f, 1.3f, 1.3f), FRotator(0.0f, 70.0f, 0.0f));
		}
		if (UStaticMesh* Skull = FCalamityVisualKit::MeshHumanSkull())
		{
			for (int32 i = 0; i < 10; ++i)
			{
				const float Ang = i * 36.0f;
				const float Rad = 420.0f + (i % 3) * 160.0f;
				const FVector Loc = Altar + FVector(FMath::Cos(FMath::DegreesToRadians(Ang)) * Rad, FMath::Sin(FMath::DegreesToRadians(Ang)) * Rad, 25.0f);
				PlaceReal(Skull, Loc, FVector(8.0f, 8.0f, 8.0f), FRotator(0.0f, Ang + 90.0f, 0.0f));
			}
		}
		if (UStaticMesh* Bones = FCalamityVisualKit::MeshBonePile())
		{
			const FVector BoneSpots[] = {
				Altar + FVector(280.0f, 180.0f, 10.0f), Altar + FVector(-320.0f, 220.0f, 10.0f),
				Altar + FVector(360.0f, -260.0f, 10.0f), Altar + FVector(-250.0f, -300.0f, 10.0f),
				Altar + FVector(0.0f, 550.0f, 10.0f), Altar + FVector(0.0f, -560.0f, 10.0f)
			};
			for (const FVector& B : BoneSpots)
			{
				PlaceReal(Bones, B, FVector(2.5f, 2.5f, 2.5f));
			}
		}
		if (UStaticMesh* Rib = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Props/RealisticHorror/Thoracic_Spine.Thoracic_Spine")))
		{
			PlaceReal(Rib, Altar + FVector(150.0f, -120.0f, 20.0f), FVector(3.0f, 3.0f, 3.0f), FRotator(0.0f, 25.0f, 0.0f));
			PlaceReal(Rib, Altar + FVector(-180.0f, 140.0f, 20.0f), FVector(2.8f, 2.8f, 2.8f), FRotator(0.0f, -40.0f, 0.0f));
		}
		if (UStaticMesh* CandleSkull = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Props/RealisticHorror/Skull.Skull")))
		{
			PlaceReal(CandleSkull, Altar + FVector(90.0f, 70.0f, 40.0f), FVector(6.0f, 6.0f, 6.0f));
			PlaceReal(CandleSkull, Altar + FVector(-100.0f, -60.0f, 40.0f), FVector(6.0f, 6.0f, 6.0f));
		}
	
		// Handmade horror props (Blender procedural, original MIT assets).
		if (UStaticMesh* Grave = FCalamityVisualKit::MeshGrave())
		{
			for (int32 i = 0; i < 8; ++i)
			{
				const float Ang = i * 45.0f + 10.0f;
				const float Rad = 700.0f + (i % 2) * 180.0f;
				const FVector Loc = Altar + FVector(FMath::Cos(FMath::DegreesToRadians(Ang)) * Rad, FMath::Sin(FMath::DegreesToRadians(Ang)) * Rad, 0.0f);
				PlaceReal(Grave, Loc, FVector(1.8f, 1.8f, 1.8f), FRotator(0.0f, Ang + 90.0f, 0.0f));
			}
		}
		if (UStaticMesh* Coffin = FCalamityVisualKit::MeshCoffin())
		{
			PlaceReal(Coffin, Altar + FVector(520.0f, -80.0f, 0.0f), FVector(1.6f, 1.6f, 1.6f), FRotator(0.0f, 15.0f, 0.0f));
			PlaceReal(Coffin, Altar + FVector(-480.0f, 140.0f, 0.0f), FVector(1.5f, 1.5f, 1.5f), FRotator(0.0f, -25.0f, 0.0f));
			PlaceReal(Coffin, Altar + FVector(200.0f, 640.0f, 0.0f), FVector(1.4f, 1.4f, 1.4f), FRotator(0.0f, 70.0f, 0.0f));
		}
		if (UStaticMesh* RuinPillar = FCalamityVisualKit::MeshCrypt())
		{
			PlaceReal(RuinPillar, Altar + FVector(900.0f, 900.0f, 0.0f), FVector(1.7f, 1.7f, 1.7f));
			PlaceReal(RuinPillar, Altar + FVector(-900.0f, 900.0f, 0.0f), FVector(1.6f, 1.6f, 1.8f), FRotator(0.0f, 30.0f, 0.0f));
			PlaceReal(RuinPillar, Altar + FVector(900.0f, -900.0f, 0.0f), FVector(1.5f, 1.5f, 1.7f), FRotator(0.0f, -20.0f, 0.0f));
			PlaceReal(RuinPillar, Altar + FVector(-900.0f, -900.0f, 0.0f), FVector(1.7f, 1.7f, 1.7f));
		}
		if (UStaticMesh* Spirit = FCalamityVisualKit::LoadImportedMesh(TEXT("/Game/Imported/Props/HandmadeHorror/HM_SpiritWraith.HM_SpiritWraith")))
		{
			PlaceReal(Spirit, Altar + FVector(0.0f, 0.0f, 80.0f), FVector(1.5f, 1.5f, 1.5f));
			PlaceReal(Spirit, Altar + FVector(1100.0f, -400.0f, 60.0f), FVector(1.4f, 1.4f, 1.4f));
			PlaceReal(Spirit, Altar + FVector(-1000.0f, 500.0f, 70.0f), FVector(1.4f, 1.4f, 1.4f));
		}
	if (SphereMesh)
		{
			TagAll(FCalamityVisualKit::SpawnMesh(
				World, SphereMesh, Altar + FVector(0.0f, 0.0f, 1400.0f), FVector(6.0f, 6.0f, 6.0f),
				FLinearColor(0.85f, 0.05f, 0.05f), FRotator::ZeroRotator, FName(TEXT("CalamityBloodMoonOrb")), false));
			FActorSpawnParameters MoonLightParams;
			MoonLightParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			if (APointLight* MoonLamp = World->SpawnActor<APointLight>(APointLight::StaticClass(), Altar + FVector(0.0f, 0.0f, 1200.0f), FRotator::ZeroRotator, MoonLightParams))
			{
				MoonLamp->Tags.AddUnique(VisualTag);
				if (UPointLightComponent* LightComp = Cast<UPointLightComponent>(MoonLamp->GetLightComponent()))
				{
					LightComp->SetIntensity(25000.0f);
					LightComp->SetLightColor(FLinearColor(1.0f, 0.12f, 0.08f));
					LightComp->SetAttenuationRadius(6000.0f);
					LightComp->SetCastShadows(false);
				}
			}
		}
	}

bool bHasDirectionalLight = false;
	for (TActorIterator<ADirectionalLight> It(World); It; ++It)
	{
		bHasDirectionalLight = true;
		break;
	}
	if (!bHasDirectionalLight)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(ADirectionalLight::StaticClass(), FVector(0.0f, 0.0f, 800.0f), FRotator(-40.0f, 40.0f, 0.0f), Params))
		{
			Sun->Tags.AddUnique(GrayboxTag);
			Sun->Tags.AddUnique(VisualTag);
			if (UDirectionalLightComponent* Light = Cast<UDirectionalLightComponent>(Sun->GetLightComponent()))
			{
				Light->SetIntensity(5.5f);
				Light->SetLightColor(FLinearColor(1.0f, 0.45f, 0.35f));
				Light->SetAtmosphereSunLight(true);
			}
		}
		if (ASkyAtmosphere* Atmosphere = World->SpawnActor<ASkyAtmosphere>(ASkyAtmosphere::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params))
		{
			Atmosphere->Tags.AddUnique(GrayboxTag);
			Atmosphere->Tags.AddUnique(VisualTag);
		}
		if (ASkyLight* SkyLight = World->SpawnActor<ASkyLight>(ASkyLight::StaticClass(), FVector(0.0f, 0.0f, 400.0f), FRotator::ZeroRotator, Params))
		{
			SkyLight->Tags.AddUnique(GrayboxTag);
			SkyLight->Tags.AddUnique(VisualTag);
			if (USkyLightComponent* SkyComponent = SkyLight->GetLightComponent())
			{
				SkyComponent->SetIntensity(1.0f);
				SkyComponent->RecaptureSky();
			}
		}
		if (AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>(AExponentialHeightFog::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params))
		{
			Fog->Tags.AddUnique(GrayboxTag);
			Fog->Tags.AddUnique(VisualTag);
			if (UExponentialHeightFogComponent* FogComp = Fog->GetComponent())
			{
				FogComp->SetFogDensity(0.035f);
				FogComp->SetFogHeightFalloff(0.12f);
				FogComp->SetFogInscatteringColor(FLinearColor(0.55f, 0.08f, 0.06f));
				FogComp->SetFullyDirectionalInscatteringColorDistance(8000.0f);
			}
		}
	}

	bool bHasAltar = false;
	for (TActorIterator<ACalamityAltar> It(World); It; ++It)
	{
		bHasAltar = true;
		break;
	}
	if (!bHasAltar && World->GetNetMode() != NM_Client)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (ACalamityAltar* Altar = World->SpawnActor<ACalamityAltar>(ACalamityAltar::StaticClass(), GetAltarLocation(), FRotator::ZeroRotator, Params))
		{
			Altar->Tags.AddUnique(GrayboxTag);
		}
	}

	UE_LOG(LogTemp, Display, TEXT("CalamityGraybox visual arena v11 built"));
}

void ACalamityGrayboxArena::BuildLocalPlaySpace()
{
    if (bBuiltLocalPlaySpace)
    {
        return;
    }
    BuildLocalPlaySpaceForWorld(GetWorld());
    bBuiltLocalPlaySpace = true;
}

void ACalamityGrayboxArena::SpawnGameplayActors()
{
    UWorld* World = GetWorld();
    if (!World || !HasAuthority() || bSpawnedGameplayActors)
    {
        return;
    }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    auto HasActorOfClass = [World](UClass* Class) -> bool
    {
        for (TActorIterator<AActor> It(World, Class); It; ++It)
        {
            return true;
        }
        return false;
    };

    if (!HasActorOfClass(ACalamityBloodMoonZone::StaticClass()))
    {
        World->SpawnActor<ACalamityBloodMoonZone>(ACalamityBloodMoonZone::StaticClass(), FVector(0.0f, 0.0f, 40.0f), FRotator::ZeroRotator, Params);
    }

    if (!HasActorOfClass(ACalamityAmmoPickup::StaticClass()))
    {
        World->SpawnActor<ACalamityAmmoPickup>(ACalamityAmmoPickup::StaticClass(), FVector(-500.0f, 250.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityAmmoPickup>(ACalamityAmmoPickup::StaticClass(), FVector(520.0f, -220.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityAmmoPickup>(ACalamityAmmoPickup::StaticClass(), FVector(-1600.0f, 200.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityAmmoPickup>(ACalamityAmmoPickup::StaticClass(), FVector(1500.0f, 1800.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityAmmoPickup>(ACalamityAmmoPickup::StaticClass(), FVector(-1800.0f, -1600.0f, 50.0f), FRotator::ZeroRotator, Params);
    }

    if (!HasActorOfClass(ACalamityHealthPickup::StaticClass()))
    {
        World->SpawnActor<ACalamityHealthPickup>(ACalamityHealthPickup::StaticClass(), FVector(-350.0f, -480.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityHealthPickup>(ACalamityHealthPickup::StaticClass(), FVector(700.0f, 640.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityHealthPickup>(ACalamityHealthPickup::StaticClass(), FVector(1900.0f, -1200.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityHealthPickup>(ACalamityHealthPickup::StaticClass(), FVector(-1200.0f, 1700.0f, 50.0f), FRotator::ZeroRotator, Params);
    }

    if (!HasActorOfClass(ACalamityCreatureSpawner::StaticClass()))
    {
        // Far corner, and the first wave waits so a standing player is not rushed immediately.
        if (ACalamityCreatureSpawner* Spawner = World->SpawnActor<ACalamityCreatureSpawner>(
                ACalamityCreatureSpawner::StaticClass(), FVector(5200.0f, 5000.0f, 100.0f), FRotator::ZeroRotator, Params))
        {
            Spawner->bSpawnImmediately = false;
            Spawner->FirstSpawnDelaySeconds = 20.0f;
            Spawner->MaxAliveCreatures = 3;
        }
        if (ACalamityCreatureSpawner* SpawnerB = World->SpawnActor<ACalamityCreatureSpawner>(
                ACalamityCreatureSpawner::StaticClass(), FVector(-5000.0f, -4800.0f, 100.0f), FRotator::ZeroRotator, Params))
        {
            SpawnerB->bSpawnImmediately = false;
            SpawnerB->FirstSpawnDelaySeconds = 35.0f;
            SpawnerB->MaxAliveCreatures = 2;
        }
    }

    if (!HasActorOfClass(ACalamityAwakeningSource::StaticClass()))
    {
        if (ACalamityAwakeningSource* Human = World->SpawnActor<ACalamityAwakeningSource>(
                ACalamityAwakeningSource::StaticClass(), FVector(900.0f, -900.0f, 50.0f), FRotator::ZeroRotator, Params))
        {
            Human->MarkToGrant = ECalamityAwakeningMark::Human;
        }
        if (ACalamityAwakeningSource* Ghost = World->SpawnActor<ACalamityAwakeningSource>(
                ACalamityAwakeningSource::StaticClass(), FVector(-1100.0f, 1000.0f, 50.0f), FRotator::ZeroRotator, Params))
        {
            Ghost->MarkToGrant = ECalamityAwakeningMark::Ghost;
            Ghost->OnConstruction(Ghost->GetActorTransform());
        }
    }

    bool bHasBot = false;
    for (TActorIterator<ACalamityHunterBot> It(World); It; ++It)
    {
        bHasBot = true;
        break;
    }
    if (!bHasBot)
    {
        struct FBotSpot { FVector Location; const TCHAR* Name; };
        const FBotSpot Spots[] = {
            { FVector(2400.0f, 2100.0f, 120.0f), TEXT("Hunter-A") },
            { FVector(2800.0f, -2300.0f, 120.0f), TEXT("Hunter-B") },
        };
        for (const FBotSpot& Spot : Spots)
        {
            const FRotator Face = (FVector::ZeroVector - Spot.Location).Rotation();
            if (ACalamityHunterBot* Bot = World->SpawnActor<ACalamityHunterBot>(
                    ACalamityHunterBot::StaticClass(), Spot.Location, FRotator(0.0f, Face.Yaw, 0.0f), Params))
            {
                if (FCString::Strcmp(Spot.Name, TEXT("Hunter-A")) == 0)
                {
                    Bot->BotDisplayName = UTF8_TO_TCHAR(u8"猎手甲");
                }
                else if (FCString::Strcmp(Spot.Name, TEXT("Hunter-B")) == 0)
                {
                    Bot->BotDisplayName = UTF8_TO_TCHAR(u8"猎手乙");
                }
                else
                {
                    Bot->BotDisplayName = Spot.Name;
                }
            }
        }
    }

    bSpawnedGameplayActors = true;
}

