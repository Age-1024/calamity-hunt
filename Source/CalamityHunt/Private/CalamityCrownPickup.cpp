// Copyright (c) 2026 Age-1024. Licensed under the MIT License.

#include "CalamityCrownPickup.h"
#include "CalamityVisualKit.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ACalamityCrownPickup::ACalamityCrownPickup()
{
    bReplicates = true;
    SetReplicateMovement(true);

    Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->InitSphereRadius(80.0f);
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    PlaceholderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderMesh"));
    PlaceholderMesh->SetupAttachment(Trigger);
    PlaceholderMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    PlaceholderMesh->SetRelativeScale3D(FVector(0.45f, 0.45f, 0.45f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        PlaceholderMesh->SetStaticMesh(SphereMesh.Object);
    }

    Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
    Label->SetupAttachment(Trigger);
    Label->SetText(FText::FromString(TEXT("CROWN / 皇印")));
    Label->SetHorizontalAlignment(EHTA_Center);
    Label->SetWorldSize(40.0f);
    Label->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
    Label->SetTextRenderColor(FColor(255, 220, 60));
}


void ACalamityCrownPickup::BeginPlay()
{
    Super::BeginPlay();
    FCalamityVisualKit::BuildCrown(this, Trigger, PlaceholderMesh);
}
