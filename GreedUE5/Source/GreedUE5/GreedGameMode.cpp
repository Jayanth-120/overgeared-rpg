#include "GreedGameMode.h"
#include "GreedPlayerState.h"
#include "GreedPlayerCharacter.h"
#include "GreedHUD.h"
#include "GreedGameState.h"
#include "GreedPlayerController.h"
#include "GreedEnemyCharacter.h"
#include "GreedNpcCharacter.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Engine/TargetPoint.h"
#include "Engine/PlayerStart.h"
#include "Engine/DirectionalLight.h"
#include "Components/StaticMeshComponent.h"

AGreedGameMode::AGreedGameMode()
{
    PlayerStateClass = AGreedPlayerState::StaticClass();
    DefaultPawnClass = AGreedPlayerCharacter::StaticClass();
    HUDClass = AGreedHUD::StaticClass();
    GameStateClass = AGreedGameState::StaticClass();
    PlayerControllerClass = AGreedPlayerController::StaticClass();
}

void AGreedGameMode::StartPlay()
{
    Super::StartPlay();
    UWorld* World = GetWorld();
    if (!World) return;
    UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
    if (Plane)
    {
        AStaticMeshActor* Ground = World->SpawnActor<AStaticMeshActor>(FVector(0.f, 0.f, -20.f), FRotator::ZeroRotator);
        if (Ground) { Ground->GetStaticMeshComponent()->SetStaticMesh(Plane); Ground->SetActorScale3D(FVector(30.f, 30.f, 1.f)); }
    }
    World->SpawnActor<ADirectionalLight>(FVector(0.f, 0.f, 800.f), FRotator(-45.f, -35.f, 0.f));
    World->SpawnActor<APlayerStart>(FVector(0.f, 0.f, 120.f), FRotator::ZeroRotator);
    if (AGreedEnemyCharacter* Enemy = World->SpawnActor<AGreedEnemyCharacter>(FVector(600.f, 0.f, 100.f), FRotator::ZeroRotator)) Enemy->EnemyId = TEXT("TrainingBeast");
    ATargetPoint* Market = World->SpawnActor<ATargetPoint>(FVector(250.f, 250.f, 100.f), FRotator::ZeroRotator);
    ATargetPoint* Wilds = World->SpawnActor<ATargetPoint>(FVector(700.f, 400.f, 100.f), FRotator::ZeroRotator);
    if (AGreedNpcCharacter* NPC = World->SpawnActor<AGreedNpcCharacter>(FVector(250.f, 200.f, 100.f), FRotator::ZeroRotator))
    {
        NPC->Occupation = TEXT("Merchant");
        if (Market) NPC->KnownDestinations.Add(Market);
        if (Wilds) NPC->KnownDestinations.Add(Wilds);
    }
    if (AGreedNpcCharacter* NPC = World->SpawnActor<AGreedNpcCharacter>(FVector(350.f, -180.f, 100.f), FRotator::ZeroRotator))
    {
        NPC->Occupation = TEXT("Scout");
        if (Market) NPC->KnownDestinations.Add(Market);
        if (Wilds) NPC->KnownDestinations.Add(Wilds);
    }
}
