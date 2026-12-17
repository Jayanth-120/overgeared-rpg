#include "GreedWorldDirectorSubsystem.h"
#include "GreedNpcCharacter.h"
#include "GreedQuestSubsystem.h"
#include "GreedGameState.h"
#include "GreedPlayerState.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Stats/Stats.h"

void UGreedWorldDirectorSubsystem::Tick(const float DeltaTime)
{
    if (!IsTickable()) return;
    SecondsUntilWorldTurn -= DeltaTime;
    if (SecondsUntilWorldTurn <= 0.f)
    {
        SecondsUntilWorldTurn = 15.f;
        AdvanceWorldTurn();
    }
}

TStatId UGreedWorldDirectorSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UGreedWorldDirectorSubsystem, STATGROUP_Tickables);
}

bool UGreedWorldDirectorSubsystem::IsTickable() const
{
    return GetWorld() && GetWorld()->GetNetMode() != NM_Client;
}

void UGreedWorldDirectorSubsystem::AdvanceWorldTurn()
{
    UWorld* World = GetWorld();
    if (!World || World->GetNetMode() == NM_Client) return;
    ++WorldTurn;
    if (AGreedGameState* State = World->GetGameState<AGreedGameState>())
        for (APlayerState* BasePlayerState : State->PlayerArray)
            if (AGreedPlayerState* Player = Cast<AGreedPlayerState>(BasePlayerState)) Player->AdvanceSkillCooldowns();
    for (TActorIterator<AGreedNpcCharacter> It(World); It; ++It)
    {
        AGreedNpcCharacter* NPC = *It;
        NPC->SimulateAutonomousTurn();
        if (NPC->CurrentGoal == EGreedNpcGoal::Quest && !ActiveEvents.IsEmpty() && FMath::FRand() < 0.2f)
            ContributeToEvent(ActiveEvents[0].EventId, 1);
    }
    for (int32 i = ActiveEvents.Num() - 1; i >= 0; --i)
    {
        FGreedWorldEvent& Event = ActiveEvents[i];
        --Event.TurnsRemaining;
        if (Event.CommunityProgress >= Event.ProgressRequired)
        {
            ResolveEvent(Event, true);
            ActiveEvents.RemoveAt(i);
        }
        else if (Event.TurnsRemaining <= 0)
        {
            ResolveEvent(Event, false);
            ActiveEvents.RemoveAt(i);
        }
    }
    EvaluateWorld();
    PublishSnapshot();
}

void UGreedWorldDirectorSubsystem::ObservePlayerAction(const FName ActionTag, const int32 Weight)
{
    if (GetWorld() && GetWorld()->GetNetMode() == NM_Client) return;
    const int32 SafeWeight = FMath::Clamp(Weight, 1, 10);
    if (ActionTag == TEXT("Combat")) Threat = FMath::Max(0.f, Threat - SafeWeight * 0.15f);
    else if (ActionTag == TEXT("Trade") || ActionTag == TEXT("Craft")) Prosperity = FMath::Min(100.f, Prosperity + SafeWeight * 0.1f);
    else if (ActionTag == TEXT("Neglect")) Threat = FMath::Min(100.f, Threat + SafeWeight * 0.2f);
    OnMetricsChanged.Broadcast(Stability, Threat, Prosperity);
    PublishSnapshot();
}

bool UGreedWorldDirectorSubsystem::ContributeToEvent(const FGuid EventId, const int32 Contribution)
{
    if (GetWorld() && GetWorld()->GetNetMode() == NM_Client) return false;
    FGreedWorldEvent* Event = ActiveEvents.FindByPredicate([EventId](const FGreedWorldEvent& Candidate)
    {
        return Candidate.EventId == EventId;
    });
    if (!Event || Event->bResolved || Contribution <= 0) return false;
    Event->CommunityProgress += FMath::Clamp(Contribution, 1, 5);
    OnEventChanged.Broadcast(*Event);
    PublishSnapshot();
    if (UGameInstance* GI = GetWorld() ? GetWorld()->GetGameInstance() : nullptr)
        if (UGreedQuestSubsystem* QuestSystem = GI->GetSubsystem<UGreedQuestSubsystem>())
            QuestSystem->RecordObjectiveProgress(FName(*FString::Printf(TEXT("help_%s"), *EventId.ToString(EGuidFormats::Digits))), FMath::Clamp(Contribution, 1, 5));
    return true;
}

void UGreedWorldDirectorSubsystem::EvaluateWorld()
{
    // Morpheus favors world-scale episodes and broad participation, rather than forcing a single outcome.
    Threat = FMath::Clamp(Threat + (WorldTurn % 3 == 0 ? 1.5f : -0.5f), 0.f, 100.f);
    Prosperity = FMath::Clamp(Prosperity + (WorldTurn % 4 == 0 ? -0.5f : 0.2f), 0.f, 100.f);
    Stability = FMath::Clamp(100.f - Threat * 0.55f + Prosperity * 0.15f, 0.f, 100.f);
    if (WorldTurn % 5 == 0 && ActiveEvents.Num() < 2)
    {
        if (Threat >= 35.f)
            StartEvent(EGreedWorldEventType::MonsterIncursion, FText::FromString(TEXT("Pressure on the frontier")), FText::FromString(TEXT("Monsters are threatening the roads. Players and residents can repel them or secure supplies.")));
        else if (Prosperity < 35.f)
            StartEvent(EGreedWorldEventType::TradeCrisis, FText::FromString(TEXT("The caravan route falters")), FText::FromString(TEXT("Merchants need escorts and goods to restore trade.")));
        else
            StartEvent(EGreedWorldEventType::RuinAwakening, FText::FromString(TEXT("An uncharted signal")), FText::FromString(TEXT("A pulse from old ruins attracts scholars, miners, and adventurers.")));
    }
    OnMetricsChanged.Broadcast(Stability, Threat, Prosperity);
}

void UGreedWorldDirectorSubsystem::StartEvent(const EGreedWorldEventType Type, const FText& Title, const FText& Description)
{
    FGreedWorldEvent Event;
    Event.EventId = FGuid::NewGuid();
    Event.Type = Type;
    Event.Title = Title;
    Event.Description = Description;
    Event.TurnsRemaining = 7;
    Event.ProgressRequired = 3;
    ActiveEvents.Add(Event);
    OnEventChanged.Broadcast(ActiveEvents.Last());
    PublishSnapshot();
    if (UGameInstance* GI = GetWorld() ? GetWorld()->GetGameInstance() : nullptr)
        if (UGreedQuestSubsystem* QuestSystem = GI->GetSubsystem<UGreedQuestSubsystem>())
        {
            FGreedQuestDefinition Definition;
            Definition.QuestId = FName(*FString::Printf(TEXT("episode_%lld"), WorldTurn));
            Definition.Title = FText::Format(FText::FromString(TEXT("Morpheus episode: {0}")), Title);
            Definition.Description = Description;
            Definition.GoldReward = 20;
            Definition.ExperienceReward = 50;
            FGreedQuestObjective Objective;
            Objective.ObjectiveId = FName(*FString::Printf(TEXT("help_%s"), *Event.EventId.ToString(EGuidFormats::Digits)));
            Objective.Description = FText::FromString(TEXT("Contribute to the ongoing community episode."));
            Objective.Required = 1;
            Definition.Objectives.Add(Objective);
            QuestSystem->PostQuest(Definition);
        }
}

void UGreedWorldDirectorSubsystem::ResolveEvent(FGreedWorldEvent& Event, const bool bSuccess)
{
    Event.bResolved = true;
    if (bSuccess)
    {
        Stability = FMath::Min(100.f, Stability + 5.f);
        Prosperity = FMath::Min(100.f, Prosperity + 4.f);
    }
    else
    {
        Threat = FMath::Min(100.f, Threat + 5.f);
        Stability = FMath::Max(0.f, Stability - 3.f);
    }
    OnEventChanged.Broadcast(Event);
    OnMetricsChanged.Broadcast(Stability, Threat, Prosperity);
    PublishSnapshot();
}

void UGreedWorldDirectorSubsystem::PublishSnapshot()
{
    if (!GetWorld()) return;
    if (AGreedGameState* State = GetWorld()->GetGameState<AGreedGameState>())
    {
        State->WorldStability = Stability;
        State->WorldThreat = Threat;
        State->WorldProsperity = Prosperity;
        State->WorldTurn = WorldTurn;
        State->ActiveWorldEvents = ActiveEvents;
        State->ForceNetUpdate();
    }
}
