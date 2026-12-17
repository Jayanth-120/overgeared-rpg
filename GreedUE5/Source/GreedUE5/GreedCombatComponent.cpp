#include "GreedCombatComponent.h"
#include "GreedInventoryComponent.h"
#include "GreedPlayerState.h"
#include "GreedWorldDirectorSubsystem.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

UGreedCombatComponent::UGreedCombatComponent() { SetIsReplicatedByDefault(true); }

void UGreedCombatComponent::Attack(AActor* Target)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) { ServerAttack(Target); return; }
    if (!IsValid(Target) || !GetOwner() || Target == GetOwner()) return;
    const double Now = GetWorld()->GetTimeSeconds();
    if (Now - LastAttackTime < AttackCooldown || GetOwner()->GetDistanceTo(Target) > AttackRange) return;
    LastAttackTime = Now;
    float Damage = BaseDamage;
    AController* OwnerController = Cast<APawn>(GetOwner()) ? Cast<APawn>(GetOwner())->GetController() : GetOwner()->GetInstigatorController();
    if (const AGreedPlayerState* PS = OwnerController ? OwnerController->GetPlayerState<AGreedPlayerState>() : nullptr)
        Damage += PS->Attributes.Strength * 0.5f;
    if (const UGreedInventoryComponent* Inventory = GetOwner()->FindComponentByClass<UGreedInventoryComponent>())
        Damage += Inventory->GetEquippedPower();
    UGameplayStatics::ApplyDamage(Target, Damage, OwnerController, GetOwner(), nullptr);
    if (GetWorld())
        if (UGreedWorldDirectorSubsystem* Director = GetWorld()->GetSubsystem<UGreedWorldDirectorSubsystem>())
        {
            Director->ObservePlayerAction(TEXT("Combat"), FMath::RoundToInt(Damage));
        }
}

void UGreedCombatComponent::ServerAttack_Implementation(AActor* Target) { Attack(Target); }

bool UGreedCombatComponent::UseActiveSkill(const FName SkillId, AActor* Target)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) { ServerUseActiveSkill(SkillId, Target); return true; }
    APawn* OwnerPawn=Cast<APawn>(GetOwner());
    AGreedPlayerState* PS=OwnerPawn&&OwnerPawn->GetController()?OwnerPawn->GetController()->GetPlayerState<AGreedPlayerState>():nullptr;
    if (!PS || !PS->CompatibleSkills.Contains(SkillId)) return false;
    FGreedSkillState* Skill=PS->Skills.FindByPredicate([SkillId](const FGreedSkillState& Existing){return Existing.SkillId==SkillId;});
    if (!Skill || Skill->bIsPassive || Skill->CooldownTurns>0) return false;
    const bool bMagic=SkillId==TEXT("EmberBolt")||SkillId==TEXT("FrostBind")||SkillId==TEXT("ManaDraw")||SkillId==TEXT("StormLance")||SkillId==TEXT("Cataclysm")||SkillId==TEXT("MagicControl");
    const int32 ManaCost=Skill->bIsUltimate?1000:(bMagic?150:0);
    if (SkillId==TEXT("ManaDraw"))
    {
        Skill->CooldownTurns=Skill->BaseCooldownTurns;
        PS->Mana=FMath::Min(PS->MaxMana,PS->Mana+300);
        return true;
    }
    if (bMagic && SkillId!=TEXT("ManaDraw") && PS->Mana<ManaCost) return false;
    const bool bUtility=SkillId==TEXT("IronStance")||SkillId==TEXT("SmokeVeil")||SkillId==TEXT("EagleFocus")||SkillId==TEXT("TemperedGuard");
    if (!bUtility && (!IsValid(Target)||Target==GetOwner()||GetOwner()->GetDistanceTo(Target)>AttackRange)) return false;
    if (bMagic) PS->Mana-=ManaCost;
    Skill->CooldownTurns=Skill->BaseCooldownTurns;
    if (!bUtility)
    {
        const UGreedInventoryComponent* Inventory=GetOwner()->FindComponentByClass<UGreedInventoryComponent>();
        float Damage=BaseDamage+Skill->Rank*3.f+(Inventory?Inventory->GetEquippedPower():0);
        if (Skill->bIsUltimate) Damage*=2.5f;
        UGameplayStatics::ApplyDamage(Target,Damage,OwnerPawn->GetController(),GetOwner(),nullptr);
    }
    if (UGameInstance* GI=GetWorld()->GetGameInstance())
        if (UGreedWorldDirectorSubsystem* Director=GetWorld()->GetSubsystem<UGreedWorldDirectorSubsystem>()) Director->ObservePlayerAction(TEXT("Combat"),Skill->Rank);
    return true;
}

void UGreedCombatComponent::ServerUseActiveSkill_Implementation(const FName SkillId, AActor* Target)
{
    UseActiveSkill(SkillId,Target);
}
