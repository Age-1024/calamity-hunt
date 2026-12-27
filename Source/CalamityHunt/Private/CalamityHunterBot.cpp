// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityHunterBot.h"
#include "CalamityVisualKit.h"
#include "CalamityGameMode.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

ACalamityBotController::ACalamityBotController()
{
    bWantsPlayerState = true;
}

ACalamityHunterBot::ACalamityHunterBot()
{
    bIsHunterBot = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = ACalamityBotController::StaticClass();
    BaseWeaponDamage = 4.0f;
    RespawnDelaySeconds = 8.0f;

    // Other players must see the bot body; the inherited body is hidden from its owner only.
    if (PlaceholderBody)
    {
        PlaceholderBody->SetOwnerNoSee(false);
    }
    if (PlaceholderWeapon)
    {
        PlaceholderWeapon->SetOnlyOwnerSee(false);
        PlaceholderWeapon->SetOwnerNoSee(false);
    }

    BotLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("BotLabel"));
    BotLabel->SetupAttachment(GetCapsuleComponent());
    BotLabel->SetRelativeLocation(FVector(0.0f, 0.0f, 125.0f));
    BotLabel->SetHorizontalAlignment(EHTA_Center);
    BotLabel->SetWorldSize(34.0f);
    BotLabel->SetTextRenderColor(FColor(255, 90, 60));
    BotLabel->SetText(FText::FromString(TEXT("猎手")));
}

void ACalamityHunterBot::BeginPlay()
{
    Super::BeginPlay();
    HomeLocation = GetActorLocation();
    if (GetWorld())
    {
        SpawnWorldTime = GetWorld()->GetTimeSeconds();
    }
    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->MaxWalkSpeed = 330.0f;
    }
    if (HasAuthority() && GetController() && GetController()->PlayerState)
    {
        GetController()->PlayerState->SetPlayerName(BotDisplayName);
    }
    UE_LOG(LogTemp, Display, TEXT("CalamityBotSpawned %s name=%s loc=%s playerState=%d"),
        *GetName(), *BotDisplayName, *GetActorLocation().ToCompactString(),
        (GetController() && GetController()->PlayerState) ? 1 : 0);
    UpdateLabel();
}

ACalamityCharacter* ACalamityHunterBot::FindPlayerTarget() const
{
    if (!GetWorld())
    {
        return nullptr;
    }
    ACalamityCharacter* Best = nullptr;
    float BestDistSq = TNumericLimits<float>::Max();
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = It->Get();
        ACalamityCharacter* Character = PC ? Cast<ACalamityCharacter>(PC->GetPawn()) : nullptr;
        if (!Character || Character->IsEliminated() || Character->IsHunterBot())
        {
            continue;
        }
        const float DistSq = FVector::DistSquared(GetActorLocation(), Character->GetActorLocation());
        if (DistSq < BestDistSq)
        {
            BestDistSq = DistSq;
            Best = Character;
        }
    }
    return Best;
}

void ACalamityHunterBot::UpdateLabel()
{
    if (!BotLabel)
    {
        return;
    }
    FString State;
    bool bAllied = false;
    if (const ACalamityGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<ACalamityGameMode>() : nullptr)
    {
        if (GetController() && GetController()->PlayerState)
        {
            for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
            {
                APlayerController* PC = It->Get();
                if (PC && GM->AreAllied(PC->PlayerState, GetController()->PlayerState))
                {
                    bAllied = true;
                    break;
                }
            }
        }
    }
    if (bEliminated)
    {
        State = TEXT("已淘汰");
    }
    else if (bAllied)
    {
        State = TEXT("盟友");
    }
    BotLabel->SetTextRenderColor(bAllied ? FColor(80, 220, 120) : FColor(255, 90, 60));
    BotLabel->SetText(FText::FromString(FString::Printf(TEXT("%s%s  %.0f"), *BotDisplayName,
        State.IsEmpty() ? TEXT("") : *(TEXT(" [") + State + TEXT("]")), Health)));

    if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
    {
        FVector ViewLoc;
        FRotator ViewRot;
        PC->GetPlayerViewPoint(ViewLoc, ViewRot);
        FCalamityVisualKit::FaceLabelToViewer(BotLabel, ViewLoc);
    }
}

void ACalamityHunterBot::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateLabel();
    if (!HasAuthority() || bEliminated || !GetWorld())
    {
        return;
    }

    ACalamityCharacter* Target = FindPlayerTarget();
    if (!Target)
    {
        return;
    }

    const ACalamityGameMode* GM = GetWorld()->GetAuthGameMode<ACalamityGameMode>();
    const bool bAllied = GM && GetController() && GM->AreAllied(GetController()->PlayerState, Target->GetController() ? Target->GetController()->PlayerState : nullptr);

    const FVector ToTarget = Target->GetActorLocation() - GetActorLocation();
    const float Distance = ToTarget.Size2D();
    const FRotator FaceRot(0.0f, ToTarget.Rotation().Yaw, 0.0f);
    SetActorRotation(FaceRot);
    if (GetController())
    {
        const FVector AimFrom = GetPawnViewLocation();
        const FVector AimTo = Target->GetPawnViewLocation();
        GetController()->SetControlRotation((AimTo - AimFrom).Rotation());
    }

    if (bAllied)
    {
        // Allies follow at a distance but do not shoot.
        if (Distance > 600.0f)
        {
            AddMovementInput(ToTarget.GetSafeNormal2D(), 1.0f);
        }
        return;
    }

    const float Now = GetWorld()->GetTimeSeconds();
    if (Distance > PreferredDistance)
    {
        AddMovementInput(ToTarget.GetSafeNormal2D(), 1.0f);
    }
    else if (Distance < PreferredDistance * 0.55f)
    {
        AddMovementInput(-ToTarget.GetSafeNormal2D(), 0.7f);
    }
    else
    {
        if (Now >= NextStrafeFlipTime)
        {
            StrafeSign = -StrafeSign;
            NextStrafeFlipTime = Now + FMath::FRandRange(1.5f, 3.0f);
        }
        AddMovementInput(FVector::CrossProduct(FVector::UpVector, ToTarget.GetSafeNormal2D()), StrafeSign * 0.6f);
    }

    if (Now - SpawnWorldTime < AggroDelaySeconds || Distance > SightRange || Now < NextBotFireTime)
    {
        return;
    }

    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(CalamityBotSight), true, this);
    const bool bBlocked = GetWorld()->LineTraceSingleByChannel(Hit, GetPawnViewLocation(), Target->GetPawnViewLocation(), ECC_Visibility, Params)
        && Hit.GetActor() != Target;
    if (bBlocked)
    {
        return;
    }

    NextBotFireTime = Now + FMath::Max(0.3f, BotFireIntervalSeconds);
    if (AmmoInMagazine <= 0)
    {
        RequestReload();
        return;
    }

    if (FMath::FRand() > HitChance && GetController())
    {
        // Deliberate miss: aim beside the target so early fights are survivable.
        const FRotator Aim = GetController()->GetControlRotation();
        GetController()->SetControlRotation(Aim + FRotator(FMath::FRandRange(-4.0f, 6.0f), (FMath::RandBool() ? 1.0f : -1.0f) * FMath::FRandRange(6.0f, 12.0f), 0.0f));
    }
    RequestFire();
}

void ACalamityHunterBot::RespawnAfterElimination()
{
    if (!HasAuthority() || !bEliminated)
    {
        return;
    }
    const FVector SavedHome = HomeLocation;
    Super::RespawnAfterElimination();
    // Return to the bot's own post instead of a player start.
    SetActorLocation(SavedHome, false, nullptr, ETeleportType::TeleportPhysics);
    if (GetWorld())
    {
        SpawnWorldTime = GetWorld()->GetTimeSeconds();
    }
    UE_LOG(LogTemp, Display, TEXT("CalamityBotRespawned %s loc=%s"), *GetName(), *GetActorLocation().ToCompactString());
}
