// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityCharacter.h"
#include "CalamityAwakeningComponent.h"
#include "CalamityVisualKit.h"
#include "CalamityHunterBot.h"
#include "CalamityAwakeningSource.h"
#include "CalamityCreature.h"
#include "CalamityGameMode.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DamageEvents.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerStart.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ACalamityCharacter::ACalamityCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    SetReplicateMovement(true);
    Health = MaxHealth;
    AmmoInMagazine = MagazineSize;
    ReserveAmmo = InitialReserveAmmo;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = true;
    bUseControllerRotationRoll = false;

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->bOrientRotationToMovement = false;
        Movement->JumpZVelocity = 520.0f;
        Movement->AirControl = 0.35f;
        Movement->MaxWalkSpeed = 600.0f;
        Movement->BrakingDecelerationWalking = 2048.0f;
    }

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;

    PlaceholderBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderBody"));
    PlaceholderBody->SetupAttachment(GetCapsuleComponent());
    PlaceholderBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    PlaceholderBody->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.7f));
    PlaceholderBody->SetRelativeLocation(FVector(0.0f, 0.0f, -96.0f));
    PlaceholderBody->SetOwnerNoSee(true);

    PlaceholderWeapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderWeapon"));
    PlaceholderWeapon->SetupAttachment(FirstPersonCamera);
    PlaceholderWeapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    PlaceholderWeapon->SetRelativeLocation(FVector(40.0f, 18.0f, -12.0f));
    PlaceholderWeapon->SetRelativeScale3D(FVector(0.45f, 0.08f, 0.08f));
    PlaceholderWeapon->SetOnlyOwnerSee(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderMesh.Succeeded())
    {
        PlaceholderBody->SetStaticMesh(CylinderMesh.Object);
    }
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        PlaceholderWeapon->SetStaticMesh(CubeMesh.Object);
    }

    AwakeningComponent = CreateDefaultSubobject<UCalamityAwakeningComponent>(TEXT("AwakeningComponent"));
}

void ACalamityCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health = FMath::Clamp(Health, 0.0f, MaxHealth);

    BuildCharacterVisuals();

    // The engine Entry map spawns the player at its own start near the origin, where the bots converge.
    // Move human players to a graybox edge start at the beginning of the match.
    if (HasAuthority() && !bIsHunterBot && Cast<APlayerController>(GetController()) && GetWorld())
    {
        ProtectedUntilWorldTime = GetWorld()->GetTimeSeconds() + 8.0f;
        FTimerHandle StartHandle;
        GetWorldTimerManager().SetTimer(StartHandle, this, &ACalamityCharacter::MoveToGrayboxStart, 0.25f, false);
    }
}

void ACalamityCharacter::MoveToGrayboxStart()
{
    if (!HasAuthority() || bIsHunterBot || !GetWorld() || !GetController())
    {
        return;
    }
    APlayerStart* Best = nullptr;
    float BestDist = TNumericLimits<float>::Max();
    for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
    {
        if (IsValid(*It) && It->ActorHasTag(FName(TEXT("CalamityGrayboxStart"))))
        {
            const float D = FVector::DistSquared2D(It->GetActorLocation(), FVector::ZeroVector);
            // Prefer the west start so the opening view faces the altar.
            const float Bias = It->GetActorLocation().X < 0.0f ? 0.0f : 1.0e7f;
            if (D + Bias < BestDist)
            {
                BestDist = D + Bias;
                Best = *It;
            }
        }
    }
    if (Best)
    {
        const FRotator Face(0.0f, Best->GetActorRotation().Yaw, 0.0f);
        FVector Loc = Best->GetActorLocation();
        Loc.Z = FMath::Max(Loc.Z, 120.0f);
        SetActorLocationAndRotation(Loc, Face, false, nullptr, ETeleportType::TeleportPhysics);
        GetController()->SetControlRotation(Face);
    }
    UE_LOG(LogTemp, Display, TEXT("CalamityPlayerStart loc=%s edgeStart=%d"), *GetActorLocation().ToCompactString(), Best ? 1 : 0);
}


void ACalamityCharacter::BuildCharacterVisuals()
{
    if (bVisualBuilt || !PlaceholderBody)
    {
        return;
    }
    bVisualBuilt = true;

    const FLinearColor Suit = bIsHunterBot
        ? FLinearColor(0.55f, 0.18f, 0.12f)
        : FLinearColor(0.18f, 0.28f, 0.38f);
    const FLinearColor Accent = bIsHunterBot
        ? FLinearColor(0.9f, 0.45f, 0.1f)
        : FLinearColor(0.2f, 0.65f, 0.95f);

    int32 HunterVariant = 0;
    if (bIsHunterBot)
    {
        static int32 BotVisualSerial = 0;
        HunterVariant = (BotVisualSerial++) % 3;
    }
    else
    {
        HunterVariant = 2;
    }
    FCalamityVisualKit::BuildHunterBody(this, PlaceholderBody, Suit, Accent, !bIsHunterBot, HunterVariant);

    if (bIsHunterBot)
    {
        if (PlaceholderWeapon)
        {
            PlaceholderWeapon->SetVisibility(false);
        }
        FCalamityVisualKit::BuildThirdPersonRifle(this, PlaceholderBody, FLinearColor(0.12f, 0.12f, 0.14f));
    }
    else if (FirstPersonCamera && PlaceholderWeapon)
    {
        UPointLightComponent* Flash = nullptr;
        FCalamityVisualKit::BuildFirstPersonRifle(this, FirstPersonCamera, PlaceholderWeapon, Flash);
        MuzzleLight = Flash;
    }
}

void ACalamityCharacter::PulseMuzzleFlash()
{
    if (!IsLocallyControlled() || !GetWorld())
    {
        return;
    }
    RecoilPitchOffset = FMath::Min(RecoilPitchOffset + 1.8f, 6.0f);
    if (MuzzleLight)
    {
        MuzzleLight->SetIntensity(12000.0f);
        MuzzleFlashUntil = GetWorld()->GetTimeSeconds() + 0.05f;
    }
}

void ACalamityCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    PollLocalMovementAndLook();
    if (IsLocallyControlled())
    {
        if (RecoilPitchOffset > 0.0f)
        {
            const float Step = FMath::Min(RecoilPitchOffset, 12.0f * DeltaSeconds);
            AddControllerPitchInput(-Step);
            RecoilPitchOffset -= Step;
        }
        if (MuzzleLight && GetWorld() && GetWorld()->GetTimeSeconds() > MuzzleFlashUntil)
        {
            MuzzleLight->SetIntensity(0.0f);
        }
    }

    if (!bIsHunterBot && IsLocallyControlled() && GetVelocity().Size2D() > 10.0f && GetWorld())
    {
        const float Now = GetWorld()->GetTimeSeconds();
        if (Now - LastMoveLogTime > 1.0f)
        {
            LastMoveLogTime = Now;
            UE_LOG(LogTemp, Display, TEXT("CalamityPlayerMoving loc=%s speed=%.0f health=%.0f eliminated=%d"),
                *GetActorLocation().ToCompactString(), GetVelocity().Size2D(), Health, bEliminated ? 1 : 0);
        }
    }
}

FVector ACalamityCharacter::GetPawnViewLocation() const
{
    if (FirstPersonCamera)
    {
        return FirstPersonCamera->GetComponentLocation();
    }
    return Super::GetPawnViewLocation();
}

void ACalamityCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    if (!PlayerInputComponent)
    {
        return;
    }

    // Movement/look are polled from keys/mouse in Tick to avoid unbound-axis spam
    // and double-application when AxisMappings also exist.

    // Direct key binds keep Play usable even if action mappings are missing.
    PlayerInputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &ACalamityCharacter::StartJump);
    PlayerInputComponent->BindKey(EKeys::SpaceBar, IE_Released, this, &ACalamityCharacter::StopJump);
    PlayerInputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ACalamityCharacter::RequestFire);
    PlayerInputComponent->BindKey(EKeys::R, IE_Pressed, this, &ACalamityCharacter::RequestReload);
    PlayerInputComponent->BindKey(EKeys::E, IE_Pressed, this, &ACalamityCharacter::RequestInteract);
    PlayerInputComponent->BindKey(EKeys::E, IE_Released, this, &ACalamityCharacter::RequestCancelCrownChannel);
    PlayerInputComponent->BindKey(EKeys::X, IE_Pressed, this, &ACalamityCharacter::RequestDropCrown);
    PlayerInputComponent->BindKey(EKeys::F, IE_Pressed, this, &ACalamityCharacter::RequestAllianceOfferNearest);
    PlayerInputComponent->BindKey(EKeys::G, IE_Pressed, this, &ACalamityCharacter::RequestAcceptAlliance);
    PlayerInputComponent->BindKey(EKeys::H, IE_Pressed, this, &ACalamityCharacter::RequestBreakAlliance);
    PlayerInputComponent->BindKey(EKeys::Q, IE_Pressed, this, &ACalamityCharacter::RequestAwakeningAbility);
}

void ACalamityCharacter::PollLocalMovementAndLook()
{
    if (!IsLocallyControlled() || bEliminated)
    {
        return;
    }

    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC)
    {
        return;
    }

    // Direct key/mouse polling only. Do not call GetInputAxisValue.
    float Forward = 0.0f;
    float Right = 0.0f;
    if (PC->IsInputKeyDown(EKeys::W)) Forward += 1.0f;
    if (PC->IsInputKeyDown(EKeys::S)) Forward -= 1.0f;
    if (PC->IsInputKeyDown(EKeys::D)) Right += 1.0f;
    if (PC->IsInputKeyDown(EKeys::A)) Right -= 1.0f;
    MoveForward(Forward);
    MoveRight(Right);

    float DeltaX = 0.0f;
    float DeltaY = 0.0f;
    PC->GetInputMouseDelta(DeltaX, DeltaY);
    Turn(DeltaX);
    LookUp(-DeltaY);
}
void ACalamityCharacter::MoveForward(float Value)
{
    if (bEliminated || FMath::IsNearlyZero(Value))
    {
        return;
    }
    AddMovementInput(GetActorForwardVector(), Value);
}

void ACalamityCharacter::MoveRight(float Value)
{
    if (bEliminated || FMath::IsNearlyZero(Value))
    {
        return;
    }
    AddMovementInput(GetActorRightVector(), Value);
}

void ACalamityCharacter::Turn(float Value)
{
    if (!bEliminated)
    {
        AddControllerYawInput(Value);
    }
}

void ACalamityCharacter::LookUp(float Value)
{
    if (!bEliminated)
    {
        AddControllerPitchInput(Value);
    }
}

void ACalamityCharacter::StartJump()
{
    if (!bEliminated)
    {
        Jump();
    }
}

void ACalamityCharacter::StopJump()
{
    StopJumping();
}

void ACalamityCharacter::RequestFire()
{
    PulseMuzzleFlash();
    if (bEliminated)
    {
        return;
    }
    if (AmmoInMagazine <= 0)
    {
        const FString Msg = bIsReloading ? TEXT("换弹中...")
            : (ReserveAmmo > 0 ? TEXT("弹匣已空 - 按 R 换弹") : TEXT("弹匣已空，且没有备用弹药"));
        NotifyCombatFeedback(Msg, false);
    }
    if (HasAuthority())
    {
        FireAuthoritative();
    }
    else
    {
        ServerFire();
    }
}

void ACalamityCharacter::ServerFire_Implementation()
{
    FireAuthoritative();
}

void ACalamityCharacter::RequestReload()
{
    if (HasAuthority())
    {
        ReloadAuthoritative();
    }
    else
    {
        ServerReload();
    }
}

void ACalamityCharacter::ServerReload_Implementation()
{
    ReloadAuthoritative();
}

void ACalamityCharacter::ReloadAuthoritative()
{
    if (!HasAuthority() || bEliminated || !GetWorld())
    {
        return;
    }
    if (bIsReloading)
    {
        return;
    }
    if (AmmoInMagazine >= MagazineSize)
    {
        NotifyCombatFeedback(TEXT("弹匣是满的"), false);
        return;
    }
    if (ReserveAmmo <= 0)
    {
        NotifyCombatFeedback(TEXT("没有备用弹药，无法换弹"), false);
        return;
    }
    bIsReloading = true;
    NotifyCombatFeedback(TEXT("换弹中..."), false);
    GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &ACalamityCharacter::FinishReload, FMath::Max(0.1f, ReloadDurationSeconds), false);
}

void ACalamityCharacter::FinishReload()
{
    if (!HasAuthority())
    {
        return;
    }
    bIsReloading = false;
    if (bEliminated)
    {
        return;
    }
    const int32 Needed = FMath::Min(MagazineSize - AmmoInMagazine, ReserveAmmo);
    AmmoInMagazine += Needed;
    ReserveAmmo -= Needed;
    NotifyCombatFeedback(FString::Printf(TEXT("换弹完成 %d / %d"), AmmoInMagazine, ReserveAmmo), false);
}

#define CALAMITY_EMPTY_RPC(Request, Server) \
    void ACalamityCharacter::Request() \
    { \
        if (HasAuthority()) \
        { \
            Server##_Implementation(); \
        } \
        else \
        { \
            Server(); \
        } \
    }

CALAMITY_EMPTY_RPC(RequestBeginCrownChannel, ServerBeginCrownChannel)
CALAMITY_EMPTY_RPC(RequestCancelCrownChannel, ServerCancelCrownChannel)
CALAMITY_EMPTY_RPC(RequestPickupDroppedCrown, ServerPickupDroppedCrown)
CALAMITY_EMPTY_RPC(RequestDropCrown, ServerDropCrown)
CALAMITY_EMPTY_RPC(RequestInteract, ServerInteract)
CALAMITY_EMPTY_RPC(RequestAcceptAlliance, ServerAcceptAlliance)
CALAMITY_EMPTY_RPC(RequestBreakAlliance, ServerBreakAlliance)
CALAMITY_EMPTY_RPC(RequestAllianceOfferNearest, ServerAllianceOfferNearest)
CALAMITY_EMPTY_RPC(RequestTameNearestCreature, ServerTameNearestCreature)
#undef CALAMITY_EMPTY_RPC

void ACalamityCharacter::ServerBeginCrownChannel_Implementation()
{
    if (!bEliminated && GetController())
    {
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->BeginCrownChannel(GetController());
        }
    }
}

void ACalamityCharacter::ServerCancelCrownChannel_Implementation()
{
    if (GetController())
    {
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->CancelCrownChannel(GetController());
        }
    }
}

void ACalamityCharacter::ServerPickupDroppedCrown_Implementation()
{
    if (!bEliminated && GetController())
    {
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->TryPickupDroppedCrown(GetController());
        }
    }
}

void ACalamityCharacter::ServerDropCrown_Implementation()
{
    if (!bEliminated && GetController())
    {
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->DropCrown(GetController());
        }
    }
}

void ACalamityCharacter::ServerInteract_Implementation()
{
    InteractAuthoritative();
}

void ACalamityCharacter::InteractAuthoritative()
{
    if (!HasAuthority() || bEliminated || !GetController() || !GetWorld())
    {
        return;
    }

    ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>();
    if (GameMode && GameMode->TryPickupDroppedCrown(GetController()))
    {
        return;
    }
    if (GameMode && GameMode->BeginCrownChannel(GetController()))
    {
        return;
    }

    if (ACalamityCreature* Creature = FindNearestCreature(250.0f))
    {
        ServerTameCreature_Implementation(Creature);
        if (Creature->IsTamed())
        {
            return;
        }
    }

    for (TActorIterator<ACalamityAwakeningSource> It(GetWorld()); It; ++It)
    {
        ACalamityAwakeningSource* Source = *It;
        if (!IsValid(Source) || Source->bConsumed)
        {
            continue;
        }
        if (AwakeningComponent)
        {
            AwakeningComponent->RequestClaimSource(Source);
            if (AwakeningComponent->Mark != ECalamityAwakeningMark::None)
            {
                return;
            }
        }
    }
}

void ACalamityCharacter::RequestAllianceOffer(APlayerState* Target)
{
    if (HasAuthority())
    {
        ServerRequestAllianceOffer_Implementation(Target);
    }
    else
    {
        ServerRequestAllianceOffer(Target);
    }
}

void ACalamityCharacter::ServerRequestAllianceOffer_Implementation(APlayerState* Target)
{
    if (!bEliminated && GetController())
    {
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->RequestAllianceOffer(GetController(), Target);
        }
    }
}

void ACalamityCharacter::ServerAllianceOfferNearest_Implementation()
{
    if (APlayerState* Target = FindNearestOtherPlayerState(6000.0f))
    {
        ServerRequestAllianceOffer_Implementation(Target);
    }
}

void ACalamityCharacter::ServerAcceptAlliance_Implementation()
{
    if (!bEliminated && GetController())
    {
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->AcceptAllianceOffer(GetController());
        }
    }
}

void ACalamityCharacter::ServerBreakAlliance_Implementation()
{
    if (GetController())
    {
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->BreakAlliance(GetController());
        }
    }
}

void ACalamityCharacter::RequestTameCreature(ACalamityCreature* Creature)
{
    if (HasAuthority())
    {
        ServerTameCreature_Implementation(Creature);
    }
    else
    {
        ServerTameCreature(Creature);
    }
}

void ACalamityCharacter::ServerTameCreature_Implementation(ACalamityCreature* Creature)
{
    if (!HasAuthority() || bEliminated || TamingItems <= 0 || !IsValid(Creature) || !GetController() ||
        FVector::DistSquared(GetActorLocation(), Creature->GetActorLocation()) > FMath::Square(250.0f))
    {
        return;
    }
    if (Creature->TryTame(GetController()))
    {
        --TamingItems;
    }
}

void ACalamityCharacter::ServerTameNearestCreature_Implementation()
{
    ServerTameCreature_Implementation(FindNearestCreature(250.0f));
}

void ACalamityCharacter::RequestAwakeningAbility()
{
    if (AwakeningComponent)
    {
        AwakeningComponent->RequestCastAbility();
    }
}

ACalamityCreature* ACalamityCharacter::FindNearestCreature(float MaxDistance) const
{
    if (!GetWorld())
    {
        return nullptr;
    }
    ACalamityCreature* Best = nullptr;
    float BestDistSq = FMath::Square(MaxDistance);
    for (TActorIterator<ACalamityCreature> It(GetWorld()); It; ++It)
    {
        ACalamityCreature* Creature = *It;
        if (!IsValid(Creature) || Creature->bIsDead)
        {
            continue;
        }
        const float DistSq = FVector::DistSquared(GetActorLocation(), Creature->GetActorLocation());
        if (DistSq <= BestDistSq)
        {
            BestDistSq = DistSq;
            Best = Creature;
        }
    }
    return Best;
}

APlayerState* ACalamityCharacter::FindNearestOtherPlayerState(float MaxDistance) const
{
    if (!GetWorld() || !GetController())
    {
        return nullptr;
    }
    APlayerState* Best = nullptr;
    float BestDistSq = FMath::Square(MaxDistance);
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* OtherPC = It->Get();
        if (!OtherPC || OtherPC == GetController() || !OtherPC->PlayerState || !OtherPC->GetPawn())
        {
            continue;
        }
        const float DistSq = FVector::DistSquared(GetActorLocation(), OtherPC->GetPawn()->GetActorLocation());
        if (DistSq <= BestDistSq)
        {
            BestDistSq = DistSq;
            Best = OtherPC->PlayerState;
        }
    }
    // Hunter bots are valid alliance targets in a solo match.
    for (TActorIterator<ACalamityCharacter> It(GetWorld()); It; ++It)
    {
        ACalamityCharacter* Bot = *It;
        if (!Bot || Bot == this || !Bot->IsHunterBot() || Bot->IsEliminated() || !Bot->GetController() || !Bot->GetController()->PlayerState)
        {
            continue;
        }
        const float DistSq = FVector::DistSquared(GetActorLocation(), Bot->GetActorLocation());
        if (DistSq <= BestDistSq)
        {
            BestDistSq = DistSq;
            Best = Bot->GetController()->PlayerState;
        }
    }
    return Best;
}

int32 ACalamityCharacter::AddReserveAmmo(int32 Amount)
{
    if (!HasAuthority() || Amount <= 0 || bEliminated)
    {
        return 0;
    }
    const int32 Added = FMath::Min(Amount, FMath::Max(0, MaxReserveAmmo - ReserveAmmo));
    ReserveAmmo += Added;
    return Added;
}

float ACalamityCharacter::ApplyHeal(float Amount)
{
    if (!HasAuthority() || bEliminated || Amount <= 0.0f)
    {
        return 0.0f;
    }
    const float Previous = Health;
    Health = FMath::Min(MaxHealth, Health + Amount);
    return Health - Previous;
}

void ACalamityCharacter::FireAuthoritative()
{
    if (!HasAuthority() || bEliminated || bIsReloading || !GetWorld() || AmmoInMagazine <= 0)
    {
        return;
    }
    const float Now = GetWorld()->GetTimeSeconds();
    if (Now - LastServerFireTime < FMath::Max(0.1f, FireIntervalSeconds))
    {
        return;
    }
    LastServerFireTime = Now;
    --AmmoInMagazine;
    bool bHitSomething = false;
    FString HitName;
    const FVector Start = GetPawnViewLocation();
    const FVector Dir = GetBaseAimRotation().Vector();
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(CalamityHitscan), true, this);
    QueryParams.AddIgnoredActor(this);
    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start + Dir * WeaponRange, ECC_Visibility, QueryParams) && Hit.GetActor())
    {
        AActor* HitActor = Hit.GetActor();
        const float Applied = UGameplayStatics::ApplyPointDamage(HitActor, BaseWeaponDamage, Dir, Hit, GetController(), this, nullptr);
        if (ACalamityCharacter* HitCharacter = Cast<ACalamityCharacter>(HitActor))
        {
            bHitSomething = Applied > 0.0f;
            HitName = HitCharacter->IsHunterBot() ? TEXT("猎手") : TEXT("玩家");
            if (bHitSomething)
            {
                HitName += FString::Printf(TEXT("  生命 %.0f"), HitCharacter->GetHealth());
            }
        }
        else if (ACalamityCreature* HitCreature = Cast<ACalamityCreature>(HitActor))
        {
            bHitSomething = Applied > 0.0f;
            HitName = FString::Printf(TEXT("异灵  生命 %.0f"), HitCreature->Health);
        }
    }

    if (!bIsHunterBot)
    {
        if (bHitSomething)
        {
            NotifyCombatFeedback(FString::Printf(TEXT("命中 %s"), *HitName), true);
        }
        else if (AmmoInMagazine <= 0)
        {
            NotifyCombatFeedback(ReserveAmmo > 0 ? TEXT("弹匣已空 - 按 R 换弹") : TEXT("弹药耗尽"), false);
        }
        UE_LOG(LogTemp, Display, TEXT("CalamityShot shooter=%s bot=%d hit=%d target=%s mag=%d reserve=%d"),
            *GetName(), bIsHunterBot ? 1 : 0, bHitSomething ? 1 : 0, *HitName, AmmoInMagazine, ReserveAmmo);
    }
    else if (bHitSomething)
    {
        UE_LOG(LogTemp, Display, TEXT("CalamityBotShot bot=%s hit=%s"), *GetName(), *HitName);
    }
}

float ACalamityCharacter::TakeDamage(float Amount, FDamageEvent const& DamageEvent, AController* InstigatorController, AActor* DamageCauser)
{
    if (!HasAuthority() || bEliminated || Amount <= 0.0f || !GetWorld())
    {
        return 0.0f;
    }
    if (IsSpawnProtected())
    {
        return 0.0f;
    }
    if (InstigatorController && GetController())
    {
        if (const ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>();
            GameMode && !GameMode->bAllowFriendlyFire && GameMode->AreAllied(InstigatorController->PlayerState, GetController()->PlayerState))
        {
            return 0.0f;
        }
    }
    const float Applied = FMath::Min(Health, Amount);
    Health = FMath::Max(0.0f, Health - Applied);
    if (!bIsHunterBot)
    {
        NotifyCombatFeedback(FString::Printf(TEXT("受到 %.0f 点伤害  生命 %.0f"), Applied, Health), false);
    }
    UE_LOG(LogTemp, Display, TEXT("CalamityDamage victim=%s bot=%d amount=%.0f health=%.0f causer=%s"),
        *GetName(), bIsHunterBot ? 1 : 0, Applied, Health, *GetNameSafe(DamageCauser));
    if (Health <= 0.0f)
    {
        Eliminate(InstigatorController);
    }
    return Applied;
}

void ACalamityCharacter::Eliminate(AController* Killer)
{
    if (!HasAuthority() || bEliminated)
    {
        return;
    }
    bEliminated = true;
    GetWorldTimerManager().ClearTimer(ReloadTimerHandle);
    bIsReloading = false;
    SetActorEnableCollision(false);
    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->DisableMovement();
    }
    if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
    {
        GameMode->HandlePlayerEliminated(GetController(), Killer);
    }

    const float Delay = FMath::Max(0.5f, RespawnDelaySeconds);
    RespawnAtWorldTime = GetWorld()->GetTimeSeconds() + Delay;
    GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &ACalamityCharacter::RespawnAfterElimination, Delay, false);
    UE_LOG(LogTemp, Display, TEXT("CalamityEliminated victim=%s bot=%d killer=%s respawnIn=%.1f"),
        *GetName(), bIsHunterBot ? 1 : 0, *GetNameSafe(Killer), Delay);
}

float ACalamityCharacter::GetRespawnRemainingSeconds() const
{
    if (!bEliminated || RespawnAtWorldTime < 0.0f || !GetWorld())
    {
        return 0.0f;
    }
    return FMath::Max(0.0f, RespawnAtWorldTime - GetWorld()->GetTimeSeconds());
}

void ACalamityCharacter::RespawnAfterElimination()
{
    if (!HasAuthority() || !bEliminated || !GetWorld())
    {
        return;
    }

    // Pick a player start; for players prefer the one farthest from living threats.
    // Prefer the graybox edge starts over whatever start the engine map already contains.
    TArray<APlayerStart*> Starts;
    TArray<APlayerStart*> EdgeStarts;
    for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
    {
        if (!IsValid(*It))
        {
            continue;
        }
        Starts.Add(*It);
        if (It->ActorHasTag(FName(TEXT("CalamityGrayboxStart"))))
        {
            EdgeStarts.Add(*It);
        }
    }
    if (!bIsHunterBot && EdgeStarts.Num() > 0)
    {
        Starts = EdgeStarts;
    }
    FVector TargetLocation = GetActorLocation();
    FRotator TargetRotation = GetActorRotation();
    if (Starts.Num() > 0)
    {
        APlayerStart* Chosen = Starts[FMath::RandHelper(Starts.Num())];
        if (!bIsHunterBot)
        {
            float BestScore = -1.0f;
            for (APlayerStart* Start : Starts)
            {
                float NearestThreat = 1.0e9f;
                for (TActorIterator<ACalamityCharacter> It(GetWorld()); It; ++It)
                {
                    ACalamityCharacter* Other = *It;
                    if (Other && Other != this && Other->IsHunterBot() && !Other->IsEliminated())
                    {
                        NearestThreat = FMath::Min(NearestThreat, FVector::Dist2D(Start->GetActorLocation(), Other->GetActorLocation()));
                    }
                }
                for (TActorIterator<ACalamityCreature> It(GetWorld()); It; ++It)
                {
                    ACalamityCreature* Creature = *It;
                    if (Creature && !Creature->bIsDead)
                    {
                        NearestThreat = FMath::Min(NearestThreat, FVector::Dist2D(Start->GetActorLocation(), Creature->GetActorLocation()));
                    }
                }
                if (NearestThreat > BestScore)
                {
                    BestScore = NearestThreat;
                    Chosen = Start;
                }
            }
        }
        TargetLocation = Chosen->GetActorLocation();
        TargetRotation = FRotator(0.0f, Chosen->GetActorRotation().Yaw, 0.0f);
    }
    TargetLocation.Z = FMath::Max(TargetLocation.Z, 120.0f);

    SetActorEnableCollision(true);
    if (UCapsuleComponent* Capsule = GetCapsuleComponent())
    {
        Capsule->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    }
    SetActorLocationAndRotation(TargetLocation, TargetRotation, false, nullptr, ETeleportType::TeleportPhysics);
    if (AController* C = GetController())
    {
        C->SetControlRotation(TargetRotation);
    }

    Health = MaxHealth;
    AmmoInMagazine = MagazineSize;
    ReserveAmmo = InitialReserveAmmo;
    bIsReloading = false;
    GetWorldTimerManager().ClearTimer(ReloadTimerHandle);
    bEliminated = false;
    RespawnAtWorldTime = -1.0f;
    if (!bIsHunterBot)
    {
        ProtectedUntilWorldTime = GetWorld()->GetTimeSeconds() + FMath::Max(0.0f, RespawnProtectionSeconds);
    }

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->StopMovementImmediately();
        Movement->SetMovementMode(MOVE_Walking);
    }

    if (!bIsHunterBot)
    {
        NotifyCombatFeedback(TEXT("已重生"), false);
        if (ACalamityGameMode* GameMode = GetWorld()->GetAuthGameMode<ACalamityGameMode>())
        {
            GameMode->HandlePlayerRespawned(GetController());
        }
    }
    ForceNetUpdate();
    UE_LOG(LogTemp, Display, TEXT("CalamityRespawned who=%s bot=%d loc=%s health=%.0f mag=%d reserve=%d collision=%d movement=%d"),
        *GetName(), bIsHunterBot ? 1 : 0, *GetActorLocation().ToCompactString(), Health, AmmoInMagazine, ReserveAmmo,
        GetActorEnableCollision() ? 1 : 0,
        GetCharacterMovement() ? static_cast<int32>(GetCharacterMovement()->MovementMode.GetValue()) : -1);
}

bool ACalamityCharacter::IsSpawnProtected() const
{
    return GetWorld() && ProtectedUntilWorldTime >= 0.0f && GetWorld()->GetTimeSeconds() < ProtectedUntilWorldTime;
}

void ACalamityCharacter::NotifyCombatFeedback(const FString& Message, bool bHitMarker)
{
    if (bIsHunterBot)
    {
        return;
    }
    if (IsLocallyControlled())
    {
        ClientCombatFeedback_Implementation(Message, bHitMarker);
    }
    else if (GetController() && Cast<APlayerController>(GetController()))
    {
        ClientCombatFeedback(Message, bHitMarker);
    }
}

void ACalamityCharacter::ClientCombatFeedback_Implementation(const FString& Message, bool bHitMarker)
{
    if (!GetWorld())
    {
        return;
    }
    const float Now = GetWorld()->GetTimeSeconds();
    if (!Message.IsEmpty())
    {
        CombatNotice = Message;
        CombatNoticeUntil = Now + 1.6f;
    }
    if (bHitMarker)
    {
        HitMarkerUntil = Now + 0.25f;
    }
}

FString ACalamityCharacter::GetCombatNotice() const
{
    if (!GetWorld() || CombatNotice.IsEmpty() || GetWorld()->GetTimeSeconds() > CombatNoticeUntil)
    {
        return FString();
    }
    return CombatNotice;
}

bool ACalamityCharacter::ShouldShowHitMarker() const
{
    return GetWorld() && GetWorld()->GetTimeSeconds() <= HitMarkerUntil;
}

void ACalamityCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACalamityCharacter, MaxHealth);
    DOREPLIFETIME(ACalamityCharacter, Health);
    DOREPLIFETIME(ACalamityCharacter, bEliminated);
    DOREPLIFETIME(ACalamityCharacter, AmmoInMagazine);
    DOREPLIFETIME(ACalamityCharacter, ReserveAmmo);
    DOREPLIFETIME(ACalamityCharacter, TamingItems);
    DOREPLIFETIME(ACalamityCharacter, bIsHunterBot);
    DOREPLIFETIME(ACalamityCharacter, RespawnAtWorldTime);
    DOREPLIFETIME(ACalamityCharacter, ProtectedUntilWorldTime);
}

