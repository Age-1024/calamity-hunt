// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CalamityPlayerController.generated.h"

UCLASS()
class CALAMITYHUNT_API ACalamityPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ACalamityPlayerController();
    virtual void BeginPlay() override;
    virtual void OnPossess(APawn* InPawn) override;
};

