#include "GreedEnemyCharacter.h"
#include "GreedPlayerState.h"
#include "GreedQuestSubsystem.h"
#include "GreedInventoryComponent.h"
#include "GreedPlayerCharacter.h"
#include "GameFramework/Controller.h"
#include "Net/UnrealNetwork.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AGreedEnemyCharacter::AGreedEnemyCharacter()
{
    bReplicates = true;
    BlockoutBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockoutBody"));
    BlockoutBody->SetupAttachment(RootComponent);
    BlockoutBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BlockoutBody->SetRelativeLocation(FVector(0.f, 0.f, -20.f));
    BlockoutBody->SetRelativeScale3D(FVector(0.9f, 0.9f, 0.9f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) BlockoutBody->SetStaticMesh(Cube.Object);
}

float AGreedEnemyCharacter::TakeDamage(const float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (!HasAuthority() || DamageAmount <= 0.f || Health <= 0.f) return 0.f;
    const float Applied = FMath::Min(Health, DamageAmount);
    Health -= Applied;
    OnHealthChanged();
    if (Health <= 0.f) Defeat(EventInstigator);
    return Applied;
}

void AGreedEnemyCharacter::Defeat(AController* EventInstigator)
{
    if (AGreedPlayerState* PS = EventInstigator ? EventInstigator->GetPlayerState<AGreedPlayerState>() : nullptr)
    {
        PS->AddExperience(20 + Level * 5);
        PS->Gold += FMath::RandRange(1, 4);
        if (UGameInstance* GI = GetGameInstance())
            if (UGreedQuestSubsystem* Quests = GI->GetSubsystem<UGreedQuestSubsystem>())
                Quests->RecordObjectiveProgress(TEXT("defeat_field_creature"), 1);
        if (AGreedPlayerCharacter* Player = Cast<AGreedPlayerCharacter>(EventInstigator->GetPawn()))
        {
            FGreedItemInstance Drop;
            Drop.ItemId = TEXT("BeastMaterial");
            Drop.DisplayName = FText::FromString(TEXT("Frontier Beast Material"));
            Drop.Grade = static_cast<EGreedItemGrade>(FMath::RandRange(0, 2));
            Drop.Power = static_cast<int32>(Drop.Grade) + 1;
            if (Player->InventoryComponent) Player->InventoryComponent->AddItem(Drop);
            if (Player->InventoryComponent && FMath::FRand() < 0.12f)
            {
                FGreedItemInstance Gear;
                Gear.ItemId = TEXT("FrontierWeapon");
                Gear.DisplayName = FText::FromString(TEXT("Unidentified Frontier Weapon"));
                const float Roll = FMath::FRand();
                Gear.Grade = Roll < 0.0002f ? EGreedItemGrade::Myth : Roll < 0.002f ? EGreedItemGrade::Legendary : Roll < 0.02f ? EGreedItemGrade::Unique : Roll < 0.08f ? EGreedItemGrade::Epic : Roll < 0.30f ? EGreedItemGrade::Rare : EGreedItemGrade::Normal;
                Gear.Power = 2 + static_cast<int32>(Gear.Grade) * 5;
                Player->InventoryComponent->AddItem(Gear);
            }
            if (Player->InventoryComponent && FMath::FRand() < 0.15f) ++Player->InventoryComponent->EnhancementStones;
        }
    }
    OnDefeated();
    Destroy();
}

void AGreedEnemyCharacter::OnRep_Health() { OnHealthChanged(); }

void AGreedEnemyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AGreedEnemyCharacter, EnemyId);
    DOREPLIFETIME(AGreedEnemyCharacter, Level);
    DOREPLIFETIME(AGreedEnemyCharacter, Health);
}
