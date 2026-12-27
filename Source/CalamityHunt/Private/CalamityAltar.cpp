// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityAltar.h"
#include "CalamityVisualKit.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ACalamityAltar::ACalamityAltar()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    PlaceholderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderMesh"));
    SetRootComponent(PlaceholderMesh);
    PlaceholderMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    PlaceholderMesh->SetCollisionProfileName(TEXT("BlockAll"));
    PlaceholderMesh->SetRelativeScale3D(FVector(1.6f, 1.6f, 1.2f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderMesh.Succeeded())
    {
        PlaceholderMesh->SetStaticMesh(CylinderMesh.Object);
    }

    Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
    Label->SetupAttachment(PlaceholderMesh);
    Label->SetText(FText::FromString(TEXT("ALTAR / 皇祭坛")));
    Label->SetHorizontalAlignment(EHTA_Center);
    Label->SetWorldSize(36.0f);
    Label->SetRelativeLocation(FVector(0.0f, 0.0f, 220.0f));
    Label->SetTextRenderColor(FColor(255, 210, 80));
}


void ACalamityAltar::BeginPlay()
{
    Super::BeginPlay();
    SetActorTickEnabled(true);
    UPointLightComponent* Glow = nullptr;
    FCalamityVisualKit::BuildAltar(this, PlaceholderMesh, Glow);
}

void ACalamityAltar::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Label || !GetWorld()) return;
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        FVector ViewLoc; FRotator ViewRot;
        PC->GetPlayerViewPoint(ViewLoc, ViewRot);
        FCalamityVisualKit::FaceLabelToViewer(Label, ViewLoc);
    }
}
