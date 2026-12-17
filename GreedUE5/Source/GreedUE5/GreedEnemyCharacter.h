#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GreedEnemyCharacter.generated.h"

class UStaticMeshComponent;

UCLASS(Blueprintable)
class GREEDUE5_API AGreedEnemyCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AGreedEnemyCharacter();
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category="Enemy") FName EnemyId = TEXT("FrontierBeast");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category="Enemy") int32 Level = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, ReplicatedUsing=OnRep_Health, Category="Enemy") float Health = 40.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy") float MaxHealth = 40.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype") TObjectPtr<UStaticMeshComponent> BlockoutBody;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
protected:
    UFUNCTION() void OnRep_Health();
    UFUNCTION(BlueprintImplementableEvent, Category="Enemy") void OnHealthChanged();
    UFUNCTION(BlueprintImplementableEvent, Category="Enemy") void OnDefeated();
private:
    void Defeat(AController* EventInstigator);
};
