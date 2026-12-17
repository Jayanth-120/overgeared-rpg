#include "GreedGameState.h"
#include "Net/UnrealNetwork.h"
#include "GreedQuestSubsystem.h"
#include "Engine/GameInstance.h"

void AGreedGameState::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority())
        if (UGameInstance* GI = GetGameInstance())
            if (UGreedQuestSubsystem* Quests = GI->GetSubsystem<UGreedQuestSubsystem>())
                PublicQuestBoard = Quests->QuestBoard;
}

void AGreedGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AGreedGameState, WorldStability);
    DOREPLIFETIME(AGreedGameState, WorldThreat);
    DOREPLIFETIME(AGreedGameState, WorldProsperity);
    DOREPLIFETIME(AGreedGameState, WorldTurn);
    DOREPLIFETIME(AGreedGameState, ActiveWorldEvents);
    DOREPLIFETIME(AGreedGameState, PublicQuestBoard);
}
