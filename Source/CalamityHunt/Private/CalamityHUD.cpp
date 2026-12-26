// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityHUD.h"
#include "CalamityAwakeningComponent.h"
#include "CalamityCharacter.h"
#include "CalamityGameState.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void ACalamityHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas)
    {
        return;
    }

    const float CenterX = Canvas->ClipX * 0.5f;
    const float CenterY = Canvas->ClipY * 0.5f;
    DrawLine(CenterX - 8.0f, CenterY, CenterX + 8.0f, CenterY, FLinearColor::White, 1.5f);
    DrawLine(CenterX, CenterY - 8.0f, CenterX, CenterY + 8.0f, FLinearColor::White, 1.5f);

    ACalamityCharacter* Character = PlayerOwner ? Cast<ACalamityCharacter>(PlayerOwner->GetPawn()) : nullptr;
    const ACalamityGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ACalamityGameState>() : nullptr;

    FString PhaseName = TEXT("未知");
    if (GameState)
    {
        switch (GameState->CurrentPhase)
        {
        case ECalamityMatchPhase::Scavenging: PhaseName = TEXT("搜刮"); break;
        case ECalamityMatchPhase::CrownContest: PhaseName = TEXT("皇印争夺"); break;
        case ECalamityMatchPhase::BloodMoon: PhaseName = TEXT("血月"); break;
        case ECalamityMatchPhase::Finished: PhaseName = TEXT("结束"); break;
        }
    }

    const float Health = Character ? Character->GetHealth() : 0.0f;
    const float MaxHealth = Character ? Character->MaxHealth : 0.0f;
    const int32 Mag = Character ? Character->AmmoInMagazine : 0;
    const int32 Reserve = Character ? Character->ReserveAmmo : 0;
    const bool bDead = Character && Character->IsEliminated();

    FString Status = FString::Printf(
        TEXT("万煞猎场灰盒  |  阶段: %s  |  生命: %.0f/%.0f  |  弹药: %d / %d%s"),
        *PhaseName, Health, MaxHealth, Mag, Reserve, bDead ? TEXT("  |  已淘汰") : TEXT(""));

    if (GameState)
    {
        Status += FString::Printf(TEXT("  |  时间: %.0fs"), GameState->MatchElapsedSeconds);
        if (GameState->CrownHolder)
        {
            Status += TEXT("  |  皇印已被持有");
        }
        else if (GameState->CrownChannelingPlayer)
        {
            Status += FString::Printf(TEXT("  |  祭坛引导: %.1fs"), GameState->CrownChannelProgressSeconds);
        }
        if (GameState->MatchWinner)
        {
            Status += TEXT("  |  对局已分出胜者");
        }
    }

    if (Character && Character->AwakeningComponent)
    {
        Status += FString::Printf(TEXT("  |  觉醒能量: %.0f"), Character->AwakeningComponent->Energy);
    }

    DrawText(Status, FLinearColor::White, 24.0f, 24.0f, GEngine ? GEngine->GetSmallFont() : nullptr, 1.15f, false);
    DrawText(TEXT("WASD 移动  鼠标 视角  左键 射击  R 换弹  E 交互/引导  X 丢弃皇印  Q 觉醒冲刺  F/G/H 结盟  Space 跳跃"),
        FLinearColor(0.85f, 0.85f, 0.85f), 24.0f, 52.0f, GEngine ? GEngine->GetSmallFont() : nullptr, 1.0f, false);
}
