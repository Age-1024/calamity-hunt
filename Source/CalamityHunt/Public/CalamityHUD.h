// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "CalamityHUD.generated.h"

UCLASS()
class CALAMITYHUNT_API ACalamityHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};

