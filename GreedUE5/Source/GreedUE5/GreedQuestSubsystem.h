#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GreedTypes.h"
#include "GreedQuestSubsystem.generated.h"

class AGreedPlayerState;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGreedQuestUpdated, const FGreedQuestInstance&, Quest);

UCLASS(BlueprintType)
class GREEDUE5_API UGreedQuestSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintAssignable, Category="Quests") FGreedQuestUpdated OnQuestUpdated;
    UPROPERTY(BlueprintReadOnly, Category="Quests") TArray<FGreedQuestInstance> QuestBoard;

    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    UFUNCTION(BlueprintCallable, Category="Quests") bool PostQuest(const FGreedQuestDefinition& Definition);
    UFUNCTION(BlueprintCallable, Category="Quests") bool AcceptQuest(FName QuestId);
    UFUNCTION(BlueprintCallable, Category="Quests") void RecordObjectiveProgress(FName ObjectiveId, int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category="Quests") bool ClaimQuest(FName QuestId, AGreedPlayerState* Player);
};
