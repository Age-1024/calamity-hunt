// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CalamityGrayboxArena.generated.h"

class ACalamityGameMode;

/** Builds a playable graybox space at runtime so the project can be tested without a saved map. */
UCLASS()
class CALAMITYHUNT_API ACalamityGrayboxArena : public AActor
{
    GENERATED_BODY()

public:
    ACalamityGrayboxArena();
    virtual void BeginPlay() override;

    static const FName GrayboxTag;
    static FVector GetAltarLocation();
    static void EnsurePlayableWorld(UWorld* World, ACalamityGameMode* GameMode, bool bSpawnGameplayActors);
    static void BuildLocalPlaySpaceForWorld(UWorld* World);

private:
    void BuildLocalPlaySpace();
    void SpawnGameplayActors();
    bool bBuiltLocalPlaySpace = false;
    bool bSpawnedGameplayActors = false;
};

