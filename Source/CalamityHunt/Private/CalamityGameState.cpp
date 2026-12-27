// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityGameState.h"
#include "CalamityGrayboxArena.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"

void ACalamityGameState::BeginPlay()
{
    Super::BeginPlay();
    if (UWorld* World = GetWorld())
    {
        const bool bClient = World->GetNetMode() == NM_Client;
        ACalamityGrayboxArena::EnsurePlayableWorld(World, nullptr, !bClient && World->GetAuthGameMode() != nullptr);
        if (bClient)
        {
            ACalamityGrayboxArena::BuildLocalPlaySpaceForWorld(World);
        }
    }
}

void ACalamityGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACalamityGameState, CurrentPhase);
    DOREPLIFETIME(ACalamityGameState, MatchWinner);
    DOREPLIFETIME(ACalamityGameState, MatchElapsedSeconds);
    DOREPLIFETIME(ACalamityGameState, CrownHolder);
    DOREPLIFETIME(ACalamityGameState, CrownChannelingPlayer);
    DOREPLIFETIME(ACalamityGameState, CrownHoldProgressSeconds);
    DOREPLIFETIME(ACalamityGameState, CrownChannelProgressSeconds);
    DOREPLIFETIME(ACalamityGameState, Alliances);
    DOREPLIFETIME(ACalamityGameState, AllianceOffers);
}

