// Copyright (c) 2026 Age-1024. Licensed under the MIT License.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CalamityAltar.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS()
class CALAMITYHUNT_API ACalamityAltar : public AActor
{
    GENERATED_BODY()

public:
    ACalamityAltar();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Crown")
    TObjectPtr<UStaticMeshComponent> PlaceholderMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Crown")
    TObjectPtr<UTextRenderComponent> Label;
};

