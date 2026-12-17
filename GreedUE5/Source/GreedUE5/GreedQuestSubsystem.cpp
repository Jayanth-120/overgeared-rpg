#include "GreedQuestSubsystem.h"
#include "GreedPlayerState.h"
#include "GreedGameState.h"
#include "Engine/World.h"

namespace
{
    void PublishQuestBoard(UObject* Context, const TArray<FGreedQuestInstance>& Board)
    {
        if (!Context || !Context->GetWorld()) return;
        if (AGreedGameState* State = Context->GetWorld()->GetGameState<AGreedGameState>())
        {
            State->PublicQuestBoard = Board;
            State->ForceNetUpdate();
        }
    }
}

void UGreedQuestSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    FGreedQuestDefinition Starter;
    Starter.QuestId = TEXT("frontier_tracks");
    Starter.Title = FText::FromString(TEXT("Tracks Beyond Briarhold"));
    Starter.Description = FText::FromString(TEXT("A locally written starter contract: investigate the nearby frontier."));
    Starter.GoldReward = 12;
    Starter.ExperienceReward = 35;
    FGreedQuestObjective Objective;
    Objective.ObjectiveId = TEXT("defeat_field_creature");
    Objective.Description = FText::FromString(TEXT("Defeat a field creature."));
    Objective.Required = 3;
    Starter.Objectives.Add(Objective);
    PostQuest(Starter);
}

bool UGreedQuestSubsystem::PostQuest(const FGreedQuestDefinition& Definition)
{
    if (GetWorld() && GetWorld()->GetNetMode() == NM_Client) return false;
    if (Definition.QuestId.IsNone() || QuestBoard.ContainsByPredicate([&](const FGreedQuestInstance& Q){ return Q.Definition.QuestId == Definition.QuestId; })) return false;
    FGreedQuestInstance Instance;
    Instance.Definition = Definition;
    QuestBoard.Add(Instance);
    OnQuestUpdated.Broadcast(QuestBoard.Last());
    PublishQuestBoard(this, QuestBoard);
    return true;
}

bool UGreedQuestSubsystem::AcceptQuest(const FName QuestId)
{
    if (GetWorld() && GetWorld()->GetNetMode() == NM_Client) return false;
    FGreedQuestInstance* Quest = QuestBoard.FindByPredicate([QuestId](const FGreedQuestInstance& Q){ return Q.Definition.QuestId == QuestId; });
    if (!Quest || Quest->Status != EGreedQuestStatus::Available) return false;
    Quest->Status = EGreedQuestStatus::Accepted;
    OnQuestUpdated.Broadcast(*Quest);
    PublishQuestBoard(this, QuestBoard);
    return true;
}

void UGreedQuestSubsystem::RecordObjectiveProgress(const FName ObjectiveId, const int32 Amount)
{
    if (GetWorld() && GetWorld()->GetNetMode() == NM_Client) return;
    if (Amount <= 0) return;
    for (FGreedQuestInstance& Quest : QuestBoard)
    {
        if (Quest.Status != EGreedQuestStatus::Accepted) continue;
        bool bAllComplete = true;
        for (FGreedQuestObjective& Objective : Quest.Definition.Objectives)
        {
            if (Objective.ObjectiveId == ObjectiveId)
                Objective.Progress = FMath::Min(Objective.Required, Objective.Progress + Amount);
            bAllComplete &= Objective.Progress >= Objective.Required;
        }
        if (bAllComplete && !Quest.Definition.Objectives.IsEmpty()) Quest.Status = EGreedQuestStatus::Completed;
        OnQuestUpdated.Broadcast(Quest);
    }
    PublishQuestBoard(this, QuestBoard);
}

bool UGreedQuestSubsystem::ClaimQuest(const FName QuestId, AGreedPlayerState* Player)
{
    if ((GetWorld() && GetWorld()->GetNetMode() == NM_Client) || !Player || !Player->HasAuthority()) return false;
    FGreedQuestInstance* Quest = QuestBoard.FindByPredicate([QuestId](const FGreedQuestInstance& Q){ return Q.Definition.QuestId == QuestId; });
    if (!Quest || Quest->Status != EGreedQuestStatus::Completed) return false;
    Player->Gold += Quest->Definition.GoldReward;
    Player->AddExperience(Quest->Definition.ExperienceReward);
    Quest->Status = EGreedQuestStatus::Claimed;
    OnQuestUpdated.Broadcast(*Quest);
    PublishQuestBoard(this, QuestBoard);
    return true;
}
