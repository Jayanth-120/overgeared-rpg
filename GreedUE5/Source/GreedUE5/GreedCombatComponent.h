#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GreedCombatComponent.generated.h"

UCLASS(ClassGroup=(Greed), meta=(BlueprintSpawnableComponent))
class GREEDUE5_API UGreedCombatComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UGreedCombatComponent();
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat") float AttackRange = 250.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat") float BaseDamage = 8.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat") float AttackCooldown = 0.8f;
    UFUNCTION(BlueprintCallable, Category="Combat") void Attack(AActor* Target);
    UFUNCTION(BlueprintCallable, Category="Skills") bool UseActiveSkill(FName SkillId, AActor* Target);
protected:
    UFUNCTION(Server, Reliable) void ServerAttack(AActor* Target);
    UFUNCTION(Server, Reliable) void ServerUseActiveSkill(FName SkillId, AActor* Target);
private:
    double LastAttackTime = -1000.0;
};
