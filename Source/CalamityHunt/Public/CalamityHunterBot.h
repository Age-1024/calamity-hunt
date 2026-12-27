// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "CalamityCharacter.h"
#include "CalamityHunterBot.generated.h"

class UTextRenderComponent;

/** AI controller for graybox hunter bots. Owns a PlayerState so bots can take part in alliances. */
UCLASS()
class CALAMITYHUNT_API ACalamityBotController : public AAIController
{
    GENERATED_BODY()
public:
    ACalamityBotController();
};

/**
 * Simple hostile hunter built on the player character: walks toward the nearest living player,
 * shoots slowly with reduced damage, and can be shot, allied (F) or eliminated.
 */
UCLASS()
class CALAMITYHUNT_API ACalamityHunterBot : public ACalamityCharacter
{
    GENERATED_BODY()
public:
    ACalamityHunterBot();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void RespawnAfterElimination() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bot")
    TObjectPtr<UTextRenderComponent> BotLabel;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bot") FString BotDisplayName = TEXT("猎手");
    /** Bots hold fire until this many seconds after they spawn. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bot") float AggroDelaySeconds = 20.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bot") float SightRange = 2600.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bot") float PreferredDistance = 1100.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bot") float BotFireIntervalSeconds = 2.4f;
    /** Chance that a bot shot is aimed well enough to hit. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bot") float HitChance = 0.22f;

private:
    float SpawnWorldTime = 0.0f;
    float NextBotFireTime = 0.0f;
    float StrafeSign = 1.0f;
    float NextStrafeFlipTime = 0.0f;
    FVector HomeLocation = FVector::ZeroVector;
    ACalamityCharacter* FindPlayerTarget() const;
    void UpdateLabel();
};
