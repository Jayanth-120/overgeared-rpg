#include "GreedNpcCharacter.h"
#include "AIController.h"
#include "Net/UnrealNetwork.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AGreedNpcCharacter::AGreedNpcCharacter()
{
    bReplicates = true;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    BlockoutBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockoutBody"));
    BlockoutBody->SetupAttachment(RootComponent);
    BlockoutBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BlockoutBody->SetRelativeLocation(FVector(0.f, 0.f, -25.f));
    BlockoutBody->SetRelativeScale3D(FVector(0.55f, 0.55f, 1.15f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) BlockoutBody->SetStaticMesh(Cube.Object);
}

void AGreedNpcCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AGreedNpcCharacter, NPCLevel);
    DOREPLIFETIME(AGreedNpcCharacter, CurrentGoal);
    DOREPLIFETIME(AGreedNpcCharacter, Reputation);
}

void AGreedNpcCharacter::SimulateAutonomousTurn()
{
    // Deterministic, inspectable decision policy for the prototype; replace with a behavior tree/utility AI later.
    FRandomStream Random(SeedCounter++ + GetUniqueID());
    const float Roll = Random.FRand();
    if (Roll < 0.15f) CurrentGoal = EGreedNpcGoal::Rest;
    else if (Roll < 0.35f) CurrentGoal = EGreedNpcGoal::Travel;
    else if (Roll < 0.55f) CurrentGoal = EGreedNpcGoal::Gather;
    else if (Roll < 0.72f) CurrentGoal = EGreedNpcGoal::Train;
    else if (Roll < 0.86f) CurrentGoal = EGreedNpcGoal::Trade;
    else if (Roll < 0.95f) CurrentGoal = EGreedNpcGoal::Quest;
    else CurrentGoal = EGreedNpcGoal::Socialize;

    if (CurrentGoal == EGreedNpcGoal::Train && Random.FRand() < 0.1f) ++NPCLevel;
    if (CurrentGoal == EGreedNpcGoal::Quest && Random.FRand() < 0.2f) ++Reputation;

    if (CurrentGoal == EGreedNpcGoal::Travel && KnownDestinations.Num() > 0)
    {
        const int32 DestinationIndex = Random.RandRange(0, KnownDestinations.Num() - 1);
        if (AActor* Destination = KnownDestinations[DestinationIndex])
            SetActorLocation(Destination->GetActorLocation(), true); // Discrete simulation turn; replace with NavMesh behavior tree for production.
    }
}
