#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GreedTypes.h"
#include "GreedWorldDirectorSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGreedWorldEventChanged, const FGreedWorldEvent&, Event);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGreedWorldMetricsChanged, float, Stability, float, Threat, float, Prosperity);

UCLASS(BlueprintType)
class GREEDUE5_API UGreedWorldDirectorSubsystem : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category="Morpheus") FGreedWorldEventChanged OnEventChanged;
    UPROPERTY(BlueprintAssignable, Category="Morpheus") FGreedWorldMetricsChanged OnMetricsChanged;
    UPROPERTY(BlueprintReadOnly, Category="Morpheus") TArray<FGreedWorldEvent> ActiveEvents;
    UPROPERTY(BlueprintReadOnly, Category="Morpheus") float Stability = 75.f;
    UPROPERTY(BlueprintReadOnly, Category="Morpheus") float Threat = 15.f;
    UPROPERTY(BlueprintReadOnly, Category="Morpheus") float Prosperity = 50.f;
    UPROPERTY(BlueprintReadOnly, Category="Morpheus") int64 WorldTurn = 0;

    UFUNCTION(BlueprintCallable, Category="Morpheus") void AdvanceWorldTurn();
    UFUNCTION(BlueprintCallable, Category="Morpheus") bool ContributeToEvent(FGuid EventId, int32 Contribution = 1);
    UFUNCTION(BlueprintCallable, Category="Morpheus") void ObservePlayerAction(FName ActionTag, int32 Weight = 1);
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;
    virtual bool IsTickable() const override;

private:
    float SecondsUntilWorldTurn = 15.f;
    void PublishSnapshot();
    void EvaluateWorld();
    void StartEvent(EGreedWorldEventType Type, const FText& Title, const FText& Description);
    void ResolveEvent(FGreedWorldEvent& Event, bool bSuccess);
};
