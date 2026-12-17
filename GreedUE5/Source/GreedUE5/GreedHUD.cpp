#include "GreedHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GreedPlayerState.h"
#include "GreedWorldDirectorSubsystem.h"
#include "GreedQuestSubsystem.h"
#include "GreedGameState.h"
#include "GameFramework/PlayerController.h"

void AGreedHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !PlayerOwner) return;
    const UFont* Font = GEngine ? GEngine->GetSmallFont() : nullptr;
    if (!Font) return;
    float X = 28.f, Y = 24.f;
    auto Line = [&](const FString& Text, const FLinearColor Color = FLinearColor::White)
    {
        DrawText(Text, Color, X, Y, Font, 1.1f, false);
        Y += 22.f;
    };
    Line(TEXT("GREED · FRONTIER SYSTEM"), FLinearColor(0.35f, 0.85f, 1.f));
    if (const AGreedPlayerState* PS = PlayerOwner->GetPlayerState<AGreedPlayerState>())
    {
        Line(FString::Printf(TEXT("%s · Lv %d · XP %lld / %lld"), *PS->PrimaryClass.ToString(), PS->Level, PS->Experience, PS->ExperienceToNextLevel()));
        Line(FString::Printf(TEXT("Gold %d · Stat points %d · STR %d AGI %d INT %d VIT %d DEX %d INS %d"), PS->Gold, PS->UnspentStatPoints, PS->Attributes.Strength, PS->Attributes.Agility, PS->Attributes.Intelligence, PS->Attributes.Vitality, PS->Attributes.Dexterity, PS->Attributes.Insight));
    }
    if (const AGreedGameState* State = GetWorld() ? GetWorld()->GetGameState<AGreedGameState>() : nullptr)
    {
        Line(FString::Printf(TEXT("MORPHEUS · Stability %.0f · Threat %.0f · Prosperity %.0f"), State->WorldStability, State->WorldThreat, State->WorldProsperity), FLinearColor(1.f, 0.8f, 0.4f));
        for (const FGreedWorldEvent& Event : State->ActiveWorldEvents)
            Line(FString::Printf(TEXT("EVENT: %s (%d/%d, %d turns)"), *Event.Title.ToString(), Event.CommunityProgress, Event.ProgressRequired, Event.TurnsRemaining));
        int32 ActiveCount = 0;
        for (const FGreedQuestInstance& Q : State->PublicQuestBoard) if (Q.Status == EGreedQuestStatus::Accepted) ++ActiveCount;
        Line(FString::Printf(TEXT("Accepted quests: %d · LMB attack · WASD move · Space jump"), ActiveCount), FLinearColor(0.75f, 0.9f, 0.75f));
    }
}
