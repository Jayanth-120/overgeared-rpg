#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GreedHUD.generated.h"

UCLASS()
class GREEDUE5_API AGreedHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
