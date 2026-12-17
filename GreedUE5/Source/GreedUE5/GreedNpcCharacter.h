#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GreedNpcCharacter.generated.h"

UENUM(BlueprintType)
enum class EGreedNpcGoal : uint8 { Rest, Travel, Gather, Train, Trade, Quest, Socialize };

UCLASS(BlueprintType)
class GREEDUE5_API AGreedNpcCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AGreedNpcCharacter();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NPC") FName Occupation = TEXT("Villager");
    UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category="NPC") int32 NPCLevel = 1;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="NPC") EGreedNpcGoal CurrentGoal = EGreedNpcGoal::Rest;
    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="NPC") TArray<TObjectPtr<AActor>> KnownDestinations;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype") TObjectPtr<class UStaticMeshComponent> BlockoutBody;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="NPC") int32 Reputation = 0;

    UFUNCTION(BlueprintCallable, Category="NPC") void SimulateAutonomousTurn();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    int32 SeedCounter = 0;
};
