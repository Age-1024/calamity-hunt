// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityAmmoPickup.h"
#include "CalamityVisualKit.h"
#include "CalamityCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ACalamityAmmoPickup::ACalamityAmmoPickup()
{
    bReplicates = true;
    Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->InitSphereRadius(90.0f);
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &ACalamityAmmoPickup::OnOverlap);

    PlaceholderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderMesh"));
    PlaceholderMesh->SetupAttachment(Trigger);
    PlaceholderMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    PlaceholderMesh->SetRelativeScale3D(FVector(0.35f, 0.35f, 0.35f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        PlaceholderMesh->SetStaticMesh(CubeMesh.Object);
    }

    Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
    Label->SetupAttachment(Trigger);
    Label->SetText(FText::FromString(TEXT("AMMO / 弹药")));
    Label->SetHorizontalAlignment(EHTA_Center);
    Label->SetWorldSize(28.0f);
    Label->SetRelativeLocation(FVector(0.0f, 0.0f, 80.0f));
    Label->SetTextRenderColor(FColor(240, 200, 40));
}

void ACalamityAmmoPickup::BeginPlay()
{
    Super::BeginPlay();
    if (UStaticMesh* Box = FCalamityVisualKit::MeshAmmoBox())
    {
        PlaceholderMesh->SetStaticMesh(Box);
        PlaceholderMesh->SetRelativeScale3D(FVector(0.8f, 0.8f, 0.8f));
    }
    else
    {
        FCalamityVisualKit::BuildAmmoCrate(this, PlaceholderMesh);
    }
}

void ACalamityAmmoPickup::OnOverlap(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (!HasAuthority() || !bAvailable)
    {
        return;
    }
    ACalamityCharacter* Character = Cast<ACalamityCharacter>(Other);
    if (!Character || Character->IsEliminated())
    {
        return;
    }
    if (Character->AddReserveAmmo(AmmoAmount) <= 0)
    {
        return;
    }
    bAvailable = false;
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
    if (RespawnSeconds > 0.0f)
    {
        GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &ACalamityAmmoPickup::RespawnPickup, RespawnSeconds, false);
    }
}

void ACalamityAmmoPickup::RespawnPickup()
{
    if (!HasAuthority())
    {
        return;
    }
    bAvailable = true;
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ForceNetUpdate();
}

