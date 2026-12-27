// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CalamityCharacter.generated.h"

class APlayerState;
class ACalamityCreature;
class UCameraComponent;
class UStaticMeshComponent;
class UPointLightComponent;
class UCalamityAwakeningComponent;
struct FDamageEvent;

UCLASS()
class CALAMITYHUNT_API ACalamityCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ACalamityCharacter();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual FVector GetPawnViewLocation() const override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Mesh")
    TObjectPtr<UStaticMeshComponent> PlaceholderBody;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Mesh")
    TObjectPtr<UStaticMeshComponent> PlaceholderWeapon;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Mesh")
    TObjectPtr<UPointLightComponent> MuzzleLight;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Awakening")
    TObjectPtr<UCalamityAwakeningComponent> AwakeningComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Replicated, Category="Combat", meta=(ClampMin="1.0")) float MaxHealth=100.0f;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat") float Health=100.0f;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat") bool bEliminated=false;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="0.0")) float BaseWeaponDamage=25.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="1.0")) float WeaponRange=10000.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Weapon", meta=(ClampMin="0.1")) float FireIntervalSeconds=0.25f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Weapon", meta=(ClampMin="1")) int32 MagazineSize=12;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat|Weapon") int32 AmmoInMagazine=12;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Weapon", meta=(ClampMin="0")) int32 InitialReserveAmmo=48;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat|Weapon") int32 ReserveAmmo=48;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Weapon", meta=(ClampMin="0")) int32 MaxReserveAmmo=120;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Weapon", meta=(ClampMin="0.1")) float ReloadDurationSeconds=1.5f;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Creature|Taming") int32 TamingItems=1;

    UFUNCTION(BlueprintCallable, Category="Combat") void RequestFire();
    UFUNCTION(BlueprintCallable, Category="Combat") void RequestReload();
    UFUNCTION(BlueprintCallable, Category="Crown") void RequestBeginCrownChannel();
    UFUNCTION(BlueprintCallable, Category="Crown") void RequestCancelCrownChannel();
    UFUNCTION(BlueprintCallable, Category="Crown") void RequestPickupDroppedCrown();
    UFUNCTION(BlueprintCallable, Category="Crown") void RequestDropCrown();
    UFUNCTION(BlueprintCallable, Category="Interact") void RequestInteract();
    UFUNCTION(BlueprintCallable, Category="Alliance") void RequestAllianceOffer(APlayerState* Target);
    UFUNCTION(BlueprintCallable, Category="Alliance") void RequestAllianceOfferNearest();
    UFUNCTION(BlueprintCallable, Category="Alliance") void RequestAcceptAlliance();
    UFUNCTION(BlueprintCallable, Category="Alliance") void RequestBreakAlliance();
    UFUNCTION(BlueprintCallable, Category="Creature") void RequestTameCreature(ACalamityCreature* Creature);
    UFUNCTION(BlueprintCallable, Category="Creature") void RequestTameNearestCreature();
    UFUNCTION(BlueprintCallable, Category="Awakening") void RequestAwakeningAbility();
    UFUNCTION(BlueprintPure, Category="Combat") bool IsEliminated() const { return bEliminated; }
    UFUNCTION(BlueprintPure, Category="Combat") float GetHealth() const { return Health; }
    /** Seconds left until this eliminated character respawns, or 0 if not waiting. */
    UFUNCTION(BlueprintPure, Category="Combat") float GetRespawnRemainingSeconds() const;
    UFUNCTION(BlueprintPure, Category="Combat") bool IsHunterBot() const { return bIsHunterBot; }
    UFUNCTION(BlueprintPure, Category="Combat") bool IsReloading() const { return bIsReloading; }
    /** Short combat message for the HUD (hit, empty magazine, reload...). Empty when expired. */
    FString GetCombatNotice() const;
    bool ShouldShowHitMarker() const;
    /** Server: restore health, ammo, collision and movement at a spawn point. */
    virtual void RespawnAfterElimination();
    void MoveToGrayboxStart();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Replicated, Category="Combat") bool bIsHunterBot = false;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="0.5")) float RespawnDelaySeconds = 4.0f;
    /** World time (server) when the pending respawn happens; negative when none. */
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat") float RespawnAtWorldTime = -1.0f;
    /** Seconds of damage immunity after a respawn, so a solo player is not killed again immediately. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat", meta=(ClampMin="0.0")) float RespawnProtectionSeconds = 6.0f;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat") float ProtectedUntilWorldTime = -1.0f;
    UFUNCTION(BlueprintPure, Category="Combat") bool IsSpawnProtected() const;

    int32 AddReserveAmmo(int32 Amount);
    float ApplyHeal(float Amount);
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
    UFUNCTION(Server, Reliable) void ServerFire();
    UFUNCTION(Server, Reliable) void ServerReload();
    UFUNCTION(Server, Reliable) void ServerBeginCrownChannel();
    UFUNCTION(Server, Reliable) void ServerCancelCrownChannel();
    UFUNCTION(Server, Reliable) void ServerPickupDroppedCrown();
    UFUNCTION(Server, Reliable) void ServerDropCrown();
    UFUNCTION(Server, Reliable) void ServerInteract();
    UFUNCTION(Server, Reliable) void ServerRequestAllianceOffer(APlayerState* Target);
    UFUNCTION(Server, Reliable) void ServerAllianceOfferNearest();
    UFUNCTION(Server, Reliable) void ServerAcceptAlliance();
    UFUNCTION(Server, Reliable) void ServerBreakAlliance();
    UFUNCTION(Server, Reliable) void ServerTameCreature(ACalamityCreature* Creature);
    UFUNCTION(Server, Reliable) void ServerTameNearestCreature();

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartJump();
    void StopJump();
    void PollLocalMovementAndLook();
    void InteractAuthoritative();
    ACalamityCreature* FindNearestCreature(float MaxDistance) const;
    APlayerState* FindNearestOtherPlayerState(float MaxDistance) const;

private:
    float LastServerFireTime=-1000.0f;
    bool bIsReloading=false;
    FTimerHandle ReloadTimerHandle;
    void FireAuthoritative();
    void NotifyCombatFeedback(const FString& Message, bool bHitMarker);
    UFUNCTION(Client, Unreliable) void ClientCombatFeedback(const FString& Message, bool bHitMarker);
    FTimerHandle RespawnTimerHandle;
    float HitMarkerUntil = -1.0f;
    float LastMoveLogTime = -100.0f;
    float CombatNoticeUntil = -1.0f;
    FString CombatNotice;
    bool bVisualBuilt = false;
    float RecoilPitchOffset = 0.0f;
    float MuzzleFlashUntil = -1.0f;
    void BuildCharacterVisuals();
    void PulseMuzzleFlash();
    void ReloadAuthoritative();
    void FinishReload();
    void Eliminate(AController* Killer);
};

