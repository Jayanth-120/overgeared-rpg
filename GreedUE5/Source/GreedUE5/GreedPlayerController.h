#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GreedPlayerController.generated.h"

UCLASS()
class GREEDUE5_API AGreedPlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="Quests") void RequestAcceptQuest(FName QuestId);
    UFUNCTION(BlueprintCallable, Category="Quests") void RequestClaimQuest(FName QuestId);
    UFUNCTION(BlueprintCallable, Category="Morpheus") void RequestWorldEventContribution(FGuid EventId, int32 Contribution = 1);
protected:
    UFUNCTION(Server, Reliable) void ServerAcceptQuest(FName QuestId);
    UFUNCTION(Server, Reliable) void ServerClaimQuest(FName QuestId);
    UFUNCTION(Server, Reliable) void ServerContributeToWorldEvent(FGuid EventId, int32 Contribution);
};
