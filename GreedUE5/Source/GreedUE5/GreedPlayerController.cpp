#include "GreedPlayerController.h"
#include "GreedQuestSubsystem.h"
#include "GreedWorldDirectorSubsystem.h"
#include "GreedPlayerState.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"

void AGreedPlayerController::RequestAcceptQuest(const FName QuestId)
{
    if (HasAuthority()) ServerAcceptQuest_Implementation(QuestId);
    else ServerAcceptQuest(QuestId);
}

void AGreedPlayerController::RequestClaimQuest(const FName QuestId)
{
    if (HasAuthority()) ServerClaimQuest_Implementation(QuestId);
    else ServerClaimQuest(QuestId);
}

void AGreedPlayerController::RequestWorldEventContribution(const FGuid EventId, const int32 Contribution)
{
    if (HasAuthority()) ServerContributeToWorldEvent_Implementation(EventId, Contribution);
    else ServerContributeToWorldEvent(EventId, Contribution);
}

void AGreedPlayerController::ServerAcceptQuest_Implementation(const FName QuestId)
{
    if (UGameInstance* GI = GetGameInstance())
        if (UGreedQuestSubsystem* Quests = GI->GetSubsystem<UGreedQuestSubsystem>()) Quests->AcceptQuest(QuestId);
}

void AGreedPlayerController::ServerClaimQuest_Implementation(const FName QuestId)
{
    if (UGameInstance* GI = GetGameInstance())
        if (UGreedQuestSubsystem* Quests = GI->GetSubsystem<UGreedQuestSubsystem>())
            Quests->ClaimQuest(QuestId, GetPlayerState<AGreedPlayerState>());
}

void AGreedPlayerController::ServerContributeToWorldEvent_Implementation(const FGuid EventId, const int32 Contribution)
{
    if (UGameInstance* GI = GetGameInstance())
        if (UWorld* World = GetWorld())
            if (UGreedWorldDirectorSubsystem* Director = World->GetSubsystem<UGreedWorldDirectorSubsystem>())
                Director->ContributeToEvent(EventId, FMath::Clamp(Contribution, 1, 3));
}
