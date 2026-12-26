// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityCharacter.h"
#include "CalamityAwakeningComponent.h"
#include "CalamityAwakeningSource.h"
#include "CalamityCreature.h"
#include "CalamityGameMode.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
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
}

void ACalamityCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    PollLocalMovementAndLook();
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

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ACalamityCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ACalamityCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ACalamityCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ACalamityCharacter::LookUp);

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

    // Axis mappings already drive MoveForward/MoveRight/Turn/LookUp when DefaultInput.ini is loaded.
    // Poll keys as a fallback so WASD still works if mappings are absent. Skip polling when any
    // mapped axis is non-zero to avoid double movement.
    const bool bMappedMove =
        !FMath::IsNearlyZero(PC->GetInputAxisValue(TEXT("MoveForward"))) ||
        !FMath::IsNearlyZero(PC->GetInputAxisValue(TEXT("MoveRight")));
    if (!bMappedMove)
    {
        float Forward = 0.0f;
        float Right = 0.0f;
        if (PC->IsInputKeyDown(EKeys::W)) Forward += 1.0f;
        if (PC->IsInputKeyDown(EKeys::S)) Forward -= 1.0f;
        if (PC->IsInputKeyDown(EKeys::D)) Right += 1.0f;
        if (PC->IsInputKeyDown(EKeys::A)) Right -= 1.0f;
        MoveForward(Forward);
        MoveRight(Right);
    }

    const bool bMappedLook =
        !FMath::IsNearlyZero(PC->GetInputAxisValue(TEXT("Turn"))) ||
        !FMath::IsNearlyZero(PC->GetInputAxisValue(TEXT("LookUp")));
    if (!bMappedLook)
    {
        float DeltaX = 0.0f;
        float DeltaY = 0.0f;
        PC->GetInputMouseDelta(DeltaX, DeltaY);
        Turn(DeltaX);
        LookUp(-DeltaY);
    }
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
    if (bEliminated)
    {
        return;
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
    if (!HasAuthority() || bEliminated || bIsReloading || AmmoInMagazine >= MagazineSize || ReserveAmmo <= 0 || !GetWorld())
    {
        return;
    }
    bIsReloading = true;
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
    if (APlayerState* Target = FindNearestOtherPlayerState(1000.0f))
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
    const FVector Start = GetPawnViewLocation();
    const FVector Dir = GetBaseAimRotation().Vector();
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(CalamityHitscan), true, this);
    QueryParams.AddIgnoredActor(this);
    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start + Dir * WeaponRange, ECC_Visibility, QueryParams) && Hit.GetActor())
    {
        UGameplayStatics::ApplyPointDamage(Hit.GetActor(), BaseWeaponDamage, Dir, Hit, GetController(), this, nullptr);
    }
}

float ACalamityCharacter::TakeDamage(float Amount, FDamageEvent const& DamageEvent, AController* InstigatorController, AActor* DamageCauser)
{
    if (!HasAuthority() || bEliminated || Amount <= 0.0f || !GetWorld())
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
}
