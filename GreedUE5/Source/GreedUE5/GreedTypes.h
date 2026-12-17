#pragma once

#include "CoreMinimal.h"
#include "GreedTypes.generated.h"

UENUM(BlueprintType)
enum class EGreedAttribute : uint8
{
    Strength, Agility, Intelligence, Vitality, Dexterity, Insight
};

UENUM(BlueprintType)
enum class EGreedItemGrade : uint8
{
    Normal, Rare, Epic, Unique, Legendary, Myth
};

UENUM(BlueprintType)
enum class EGreedClassRating : uint8 { Normal, Rare, Epic, Unique, Legendary, Myth };

UENUM(BlueprintType)
enum class EGreedWorldEventType : uint8
{
    MonsterIncursion, TradeCrisis, RuinAwakening, PublicTrial, FactionConflict
};

USTRUCT(BlueprintType)
struct FGreedAttributeBlock
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Strength = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Agility = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Intelligence = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Vitality = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Dexterity = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Insight = 0;
};

USTRUCT(BlueprintType)
struct FGreedSkillState
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName SkillId = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Rank = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 CooldownTurns = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 BaseCooldownTurns = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bIsPassive = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bIsUltimate = false;
};

USTRUCT(BlueprintType)
struct FGreedItemInstance
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ItemId = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EGreedItemGrade Grade = EGreedItemGrade::Normal;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0", ClampMax="10")) int32 Enhancement = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Power = 0;
};

USTRUCT(BlueprintType)
struct FGreedWorldEvent
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FGuid EventId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EGreedWorldEventType Type = EGreedWorldEventType::MonsterIncursion;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Title;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 TurnsRemaining = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 CommunityProgress = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 ProgressRequired = 3;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bResolved = false;
};

UENUM(BlueprintType)
enum class EGreedQuestStatus : uint8 { Available, Accepted, Completed, Failed, Claimed };

USTRUCT(BlueprintType)
struct FGreedQuestObjective
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ObjectiveId = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Required = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 Progress = 0;
};

USTRUCT(BlueprintType)
struct FGreedQuestDefinition
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName QuestId = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Title;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FGreedQuestObjective> Objectives;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 GoldReward = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int64 ExperienceReward = 0;
};

USTRUCT(BlueprintType)
struct FGreedQuestInstance
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FGreedQuestDefinition Definition;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) EGreedQuestStatus Status = EGreedQuestStatus::Available;
};
