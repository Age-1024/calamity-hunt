// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityGrayboxArena.h"
#include "CalamityAltar.h"
#include "CalamityAmmoPickup.h"
#include "CalamityAwakeningSource.h"
#include "CalamityBloodMoonZone.h"
#include "CalamityCreatureSpawner.h"
#include "CalamityGameMode.h"
#include "CalamityHealthPickup.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyAtmosphere.h"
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

void ACalamityGrayboxArena::BuildLocalPlaySpaceForWorld(UWorld* World)
{
    if (!World)
    {
        return;
    }

    TArray<AActor*> Existing;
    UGameplayStatics::GetAllActorsWithTag(World, GrayboxTag, Existing);
    for (AActor* Actor : Existing)
    {
        if (Actor && Actor->IsA<AStaticMeshActor>())
        {
            return;
        }
    }

    UStaticMesh* CubeMesh = LoadBasicMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* CylinderMesh = LoadBasicMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));

    // Cube is 100uu. Scale 160x160x1 makes a 160m x 160m floor, thick enough to stand on.
    SpawnGrayboxMesh(World, CubeMesh, FVector(0.0f, 0.0f, -50.0f), FVector(160.0f, 160.0f, 1.0f));

    const float WallDistance = 7900.0f;
    SpawnGrayboxMesh(World, CubeMesh, FVector(WallDistance, 0.0f, 200.0f), FVector(1.0f, 160.0f, 5.0f));
    SpawnGrayboxMesh(World, CubeMesh, FVector(-WallDistance, 0.0f, 200.0f), FVector(1.0f, 160.0f, 5.0f));
    SpawnGrayboxMesh(World, CubeMesh, FVector(0.0f, WallDistance, 200.0f), FVector(160.0f, 1.0f, 5.0f));
    SpawnGrayboxMesh(World, CubeMesh, FVector(0.0f, -WallDistance, 200.0f), FVector(160.0f, 1.0f, 5.0f));

    // Cover blocks so hitscan has nearby targets even before creatures spawn.
    SpawnGrayboxMesh(World, CubeMesh, FVector(600.0f, 400.0f, 75.0f), FVector(2.0f, 2.0f, 1.5f));
    SpawnGrayboxMesh(World, CubeMesh, FVector(-700.0f, -350.0f, 75.0f), FVector(2.5f, 1.5f, 1.5f));
    SpawnGrayboxMesh(World, CubeMesh, FVector(350.0f, -800.0f, 100.0f), FVector(1.5f, 3.0f, 2.0f));
    SpawnGrayboxMesh(World, CylinderMesh, FVector(-400.0f, 750.0f, 80.0f), FVector(1.4f, 1.4f, 1.6f));

    bool bHasPlayerStart = false;
    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        bHasPlayerStart = true;
        break;
    }
    if (!bHasPlayerStart)
    {
        const FVector Starts[] = {
            FVector(-1800.0f, 0.0f, 120.0f),
            FVector(1800.0f, 0.0f, 120.0f),
            FVector(0.0f, -1800.0f, 120.0f),
            FVector(0.0f, 1800.0f, 120.0f)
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
        if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(ADirectionalLight::StaticClass(), FVector(0.0f, 0.0f, 800.0f), FRotator(-50.0f, 35.0f, 0.0f), Params))
        {
            Sun->Tags.AddUnique(GrayboxTag);
            if (UDirectionalLightComponent* Light = Cast<UDirectionalLightComponent>(Sun->GetLightComponent()))
            {
                Light->SetIntensity(12.0f);
                Light->SetAtmosphereSunLight(true);
            }
        }
        if (ASkyAtmosphere* Atmosphere = World->SpawnActor<ASkyAtmosphere>(ASkyAtmosphere::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params))
        {
            Atmosphere->Tags.AddUnique(GrayboxTag);
        }
        if (ASkyLight* SkyLight = World->SpawnActor<ASkyLight>(ASkyLight::StaticClass(), FVector(0.0f, 0.0f, 400.0f), FRotator::ZeroRotator, Params))
        {
            SkyLight->Tags.AddUnique(GrayboxTag);
            if (USkyLightComponent* SkyComponent = SkyLight->GetLightComponent())
            {
                SkyComponent->SetIntensity(1.2f);
                SkyComponent->RecaptureSky();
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
    }

    if (!HasActorOfClass(ACalamityHealthPickup::StaticClass()))
    {
        World->SpawnActor<ACalamityHealthPickup>(ACalamityHealthPickup::StaticClass(), FVector(-350.0f, -480.0f, 50.0f), FRotator::ZeroRotator, Params);
        World->SpawnActor<ACalamityHealthPickup>(ACalamityHealthPickup::StaticClass(), FVector(700.0f, 640.0f, 50.0f), FRotator::ZeroRotator, Params);
    }

    if (!HasActorOfClass(ACalamityCreatureSpawner::StaticClass()))
    {
        if (ACalamityCreatureSpawner* Spawner = World->SpawnActor<ACalamityCreatureSpawner>(
                ACalamityCreatureSpawner::StaticClass(), FVector(1400.0f, 900.0f, 100.0f), FRotator::ZeroRotator, Params))
        {
            Spawner->bSpawnImmediately = true;
            Spawner->MaxAliveCreatures = 3;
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

    bSpawnedGameplayActors = true;
}
