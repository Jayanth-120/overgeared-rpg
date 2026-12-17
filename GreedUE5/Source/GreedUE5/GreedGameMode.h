#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GreedGameMode.generated.h"

UCLASS()
class GREEDUE5_API AGreedGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AGreedGameMode();
    virtual void StartPlay() override;
};
