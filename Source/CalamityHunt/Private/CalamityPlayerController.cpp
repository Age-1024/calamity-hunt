// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#include "CalamityPlayerController.h"
#include "Camera/PlayerCameraManager.h"

ACalamityPlayerController::ACalamityPlayerController()
{
    bShowMouseCursor = false;
    bEnableClickEvents = false;
    bEnableMouseOverEvents = false;
}

void ACalamityPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
    if (PlayerCameraManager)
    {
        PlayerCameraManager->ViewPitchMin = -89.0f;
        PlayerCameraManager->ViewPitchMax = 89.0f;
    }
}

void ACalamityPlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
}

