// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityHUD.h"
#include "CalamityAwakeningComponent.h"
#include "CalamityCharacter.h"
#include "CalamityGameState.h"
#include "CalamityGrayboxArena.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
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

    DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.55f), 12.0f, 14.0f, Canvas->ClipX - 24.0f, 62.0f);
    DrawText(Status, FLinearColor::White, 24.0f, 24.0f, GEngine ? GEngine->GetSmallFont() : nullptr, 1.15f, false);
    DrawText(TEXT("WASD 移动  鼠标 视角  左键 射击  R 换弹  E 交互/引导  X 丢弃皇印  Q 觉醒冲刺  F/G/H 结盟  Space 跳跃"),
        FLinearColor(0.85f, 0.85f, 0.85f), 24.0f, 52.0f, GEngine ? GEngine->GetSmallFont() : nullptr, 1.0f, false);

    UFont* LargeFont = GEngine ? GEngine->GetLargeFont() : nullptr;
    UFont* MediumFont = GEngine ? GEngine->GetMediumFont() : nullptr;


    // Health bar
    if (Character && MaxHealth > 0.0f)
    {
        const float BarW = 280.0f;
        const float BarH = 18.0f;
        const float BarX = 24.0f;
        const float BarY = Canvas->ClipY - 96.0f;
        const float Pct = FMath::Clamp(Health / MaxHealth, 0.0f, 1.0f);
        DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.65f), BarX - 2.0f, BarY - 2.0f, BarW + 4.0f, BarH + 4.0f);
        DrawRect(FLinearColor(0.15f, 0.15f, 0.15f, 0.9f), BarX, BarY, BarW, BarH);
        DrawRect(FLinearColor(0.15f + (1.0f - Pct) * 0.7f, 0.75f * Pct, 0.18f, 0.95f), BarX, BarY, BarW * Pct, BarH);
        DrawText(FString::Printf(TEXT("%.0f / %.0f"), Health, MaxHealth), FLinearColor::White, BarX + 8.0f, BarY - 1.0f, MediumFont, 1.05f, false);

        // Altar compass (top center)
        const FVector Altar = ACalamityGrayboxArena::GetAltarLocation();
        const FVector PlayerLoc = Character->GetActorLocation();
        FVector ToAltar = Altar - PlayerLoc;
        ToAltar.Z = 0.0f;
        const float DistM = ToAltar.Size() / 100.0f;
        if (APlayerController* PC = PlayerOwner)
        {
            FVector ViewLoc; FRotator ViewRot;
            PC->GetPlayerViewPoint(ViewLoc, ViewRot);
            const float RelYaw = FRotator::NormalizeAxis(ToAltar.Rotation().Yaw - ViewRot.Yaw);
            const FString Compass = FString::Printf(TEXT("祭坛 %.0fm  %s"), DistM,
                FMath::Abs(RelYaw) < 18.0f ? TEXT("[正前方]") :
                (RelYaw > 0.0f ? TEXT("[右侧 ->]") : TEXT("[<- 左侧]")));
            float CW = 0.0f, CH = 0.0f;
            GetTextSize(Compass, CW, CH, MediumFont, 1.15f);
            DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.45f), CenterX - CW * 0.5f - 12.0f, 86.0f, CW + 24.0f, 28.0f);
            DrawText(Compass, FLinearColor(1.0f, 0.85f, 0.35f), CenterX - CW * 0.5f, 90.0f, MediumFont, 1.15f, false);
        }
    }

    if (Character && !bDead)
    {
        // Ammo readout, large and obvious when the magazine is empty.
        const bool bMagEmpty = Mag <= 0;
        FString AmmoText = FString::Printf(TEXT("弹匣 %d / %d    备用 %d"), Mag, Character->MagazineSize, Reserve);
        if (Character->IsReloading())
        {
            AmmoText += TEXT("    换弹中...");
        }
        else if (bMagEmpty)
        {
            AmmoText += Reserve > 0 ? TEXT("    弹匣已空 - 按 R 换弹") : TEXT("    弹药耗尽");
        }
        DrawText(AmmoText, bMagEmpty ? FLinearColor(1.0f, 0.35f, 0.2f) : FLinearColor::White,
            Canvas->ClipX - 560.0f, Canvas->ClipY - 70.0f, MediumFont, 1.3f, false);

        const FString Notice = Character->GetCombatNotice();
        if (!Notice.IsEmpty())
        {
            float NW = 0.0f, NH = 0.0f;
            GetTextSize(Notice, NW, NH, MediumFont, 1.4f);
            DrawText(Notice, FLinearColor(1.0f, 0.9f, 0.3f), CenterX - NW * 0.5f, CenterY + 40.0f, MediumFont, 1.4f, false);
        }
        if (Character->ShouldShowHitMarker())
        {
            const FLinearColor HitColor(1.0f, 0.2f, 0.15f);
            DrawLine(CenterX - 16.0f, CenterY - 16.0f, CenterX - 6.0f, CenterY - 6.0f, HitColor, 2.5f);
            DrawLine(CenterX + 16.0f, CenterY - 16.0f, CenterX + 6.0f, CenterY - 6.0f, HitColor, 2.5f);
            DrawLine(CenterX - 16.0f, CenterY + 16.0f, CenterX - 6.0f, CenterY + 6.0f, HitColor, 2.5f);
            DrawLine(CenterX + 16.0f, CenterY + 16.0f, CenterX + 6.0f, CenterY + 6.0f, HitColor, 2.5f);
        }
    }

    if (bDead)
    {
        const float Remaining = Character->GetRespawnRemainingSeconds();
        const FString DeadText = TEXT("你已被淘汰");
        const FString RespawnText = Remaining > 0.0f
            ? FString::Printf(TEXT("%.0f 秒后重生"), FMath::CeilToFloat(Remaining))
            : TEXT("正在重生...");
        float W = 0.0f, H = 0.0f;
        GetTextSize(DeadText, W, H, LargeFont, 2.0f);
        DrawText(DeadText, FLinearColor(1.0f, 0.25f, 0.2f), CenterX - W * 0.5f, CenterY - 90.0f, LargeFont, 2.0f, false);
        GetTextSize(RespawnText, W, H, LargeFont, 1.6f);
        DrawText(RespawnText, FLinearColor::White, CenterX - W * 0.5f, CenterY - 30.0f, LargeFont, 1.6f, false);
    }
}

