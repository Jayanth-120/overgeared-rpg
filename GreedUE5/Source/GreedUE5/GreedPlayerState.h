#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "GreedTypes.h"
#include "GreedPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGreedLevelChanged, int32, NewLevel, int32, UnspentPoints);

UCLASS(BlueprintType)
class GREEDUE5_API AGreedPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    AGreedPlayerState();
    virtual void BeginPlay() override;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Progression") int32 Level = 1;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Progression") int64 Experience = 0;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Progression") int32 UnspentStatPoints = 0;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Progression") int32 Gold = 10;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Progression") int32 Mana = 100;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Progression") int32 MaxMana = 100;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Progression") FGreedAttributeBlock Attributes;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Class") FName PrimaryClass = TEXT("Unassigned");
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Class") EGreedClassRating ClassRating = EGreedClassRating::Normal;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Class") TArray<FName> CompatibleSkills;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Skills") TArray<FGreedSkillState> Skills;
    UPROPERTY(BlueprintAssignable, Category="Progression") FGreedLevelChanged OnLevelChanged;

    UFUNCTION(BlueprintCallable, Category="Progression") void AddExperience(int64 Amount);
    UFUNCTION(BlueprintCallable, Category="Progression") bool SpendAttributePoint(EGreedAttribute Attribute);
    UFUNCTION(BlueprintCallable, Category="Progression") void RequestSpendAttributePoint(EGreedAttribute Attribute);
    UFUNCTION(BlueprintCallable, Category="Class") void SetPrimaryClass(FName ClassId, const TArray<FName>& AllowedSkillIds);
    UFUNCTION(BlueprintCallable, Category="Skills") bool ImproveSkill(FName SkillId, int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category="Skills") void RequestImproveSkill(FName SkillId, int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category="Skills") void AdvanceSkillCooldowns();
    UFUNCTION(BlueprintPure, Category="Progression") int64 ExperienceToNextLevel() const;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    void ApplyAttributePoint(EGreedAttribute Attribute);
    void InitializeRandomStarterClass();
    UFUNCTION(Server, Reliable) void ServerSpendAttributePoint(EGreedAttribute Attribute);
    UFUNCTION(Server, Reliable) void ServerImproveSkill(FName SkillId, int32 Amount);
};
