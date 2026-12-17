#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GreedTypes.h"
#include "GreedGameState.generated.h"

UCLASS()
class GREEDUE5_API AGreedGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Morpheus") float WorldStability = 75.f;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Morpheus") float WorldThreat = 15.f;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Morpheus") float WorldProsperity = 50.f;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Morpheus") int64 WorldTurn = 0;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Morpheus") TArray<FGreedWorldEvent> ActiveWorldEvents;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Quests") TArray<FGreedQuestInstance> PublicQuestBoard;
    virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
