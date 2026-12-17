#include "GreedPlayerState.h"
#include "Net/UnrealNetwork.h"

AGreedPlayerState::AGreedPlayerState()
{
    bReplicates = true;
}

void AGreedPlayerState::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority() && PrimaryClass == TEXT("Unassigned")) InitializeRandomStarterClass();
}

void AGreedPlayerState::InitializeRandomStarterClass()
{
    static const TArray<FName> StarterJobs={TEXT("Swordsman"),TEXT("Archer"),TEXT("Mage"),TEXT("Assassin"),TEXT("Blacksmith"),TEXT("Miner"),TEXT("Tailor"),TEXT("Chef"),TEXT("Merchant"),TEXT("Scout"),TEXT("Orator"),TEXT("Fisher"),TEXT("MartialArtist"),TEXT("Priest"),TEXT("Necromancer"),TEXT("Alchemist"),TEXT("Hunter"),TEXT("Farmer"),TEXT("Carpenter"),TEXT("Bard")};
    static const TArray<FName> HiddenLegends={TEXT("LegendaryBlacksmith"),TEXT("SwordSaint"),TEXT("BowSaint"),TEXT("LegendaryAssassin"),TEXT("LegendaryMagician"),TEXT("DemonSlayer"),TEXT("LegendaryTailor"),TEXT("LegendaryMiner")};
    const bool bLegendary = FMath::FRand() < 0.008f;
    PrimaryClass = bLegendary ? HiddenLegends[FMath::RandRange(0,HiddenLegends.Num()-1)] : StarterJobs[FMath::RandRange(0,StarterJobs.Num()-1)];
    ClassRating = bLegendary ? EGreedClassRating::Legendary : EGreedClassRating::Normal;
    if (PrimaryClass == TEXT("Mage") || PrimaryClass == TEXT("Priest") || PrimaryClass == TEXT("Necromancer") || PrimaryClass == TEXT("Alchemist") || PrimaryClass == TEXT("LegendaryMagician")) MaxMana = Mana = 1000;
    TArray<FName> Allowed;
    auto AddSkills=[&](std::initializer_list<const TCHAR*> Names){for(const TCHAR* Name:Names)Allowed.Add(FName(Name));};
    if (PrimaryClass==TEXT("Archer")||PrimaryClass==TEXT("BowSaint")||PrimaryClass==TEXT("Hunter")||PrimaryClass==TEXT("Scout")) AddSkills({TEXT("QuickShot"),TEXT("PinningArrow"),TEXT("EagleFocus"),TEXT("PiercingVolley"),TEXT("StarfallBarrage"),TEXT("ArcheryMastery")});
    else if (PrimaryClass==TEXT("Mage")||PrimaryClass==TEXT("Priest")||PrimaryClass==TEXT("Necromancer")||PrimaryClass==TEXT("Alchemist")||PrimaryClass==TEXT("LegendaryMagician")) AddSkills({TEXT("EmberBolt"),TEXT("FrostBind"),TEXT("ManaDraw"),TEXT("StormLance"),TEXT("Cataclysm"),TEXT("MagicControl")});
    else if (PrimaryClass==TEXT("Assassin")||PrimaryClass==TEXT("LegendaryAssassin")) AddSkills({TEXT("BackstepStrike"),TEXT("SmokeVeil"),TEXT("VenomEdge"),TEXT("ShadowLunge"),TEXT("NightfallExecution"),TEXT("DaggerMastery")});
    else if (PrimaryClass==TEXT("Blacksmith")||PrimaryClass==TEXT("LegendaryBlacksmith")) AddSkills({TEXT("Hammerfall"),TEXT("TemperedGuard"),TEXT("Sparksurge"),TEXT("AnvilCrash"),TEXT("LegendaryForgeArt"),TEXT("Blacksmithing"),TEXT("Swordsmanship")});
    else AddSkills({TEXT("CrescentCut"),TEXT("GuardBreak"),TEXT("IronStance"),TEXT("RisingEdge"),TEXT("WorldCleavingArc"),TEXT("SwordMastery")});
    SetPrimaryClass(PrimaryClass,Allowed);
    for (const FName SkillId:Allowed)
    {
        FGreedSkillState Skill; Skill.SkillId=SkillId;
        Skill.bIsPassive=SkillId.ToString().Contains(TEXT("Mastery"))||SkillId==TEXT("MagicControl")||SkillId==TEXT("Blacksmithing");
        Skill.bIsUltimate=SkillId==TEXT("StarfallBarrage")||SkillId==TEXT("Cataclysm")||SkillId==TEXT("NightfallExecution")||SkillId==TEXT("LegendaryForgeArt")||SkillId==TEXT("WorldCleavingArc");
        Skill.BaseCooldownTurns=Skill.bIsUltimate?10:(Skill.bIsPassive?0:3);
        Skills.Add(Skill);
    }
}

int64 AGreedPlayerState::ExperienceToNextLevel() const
{
    return 100 + static_cast<int64>(Level) * 20;
}

void AGreedPlayerState::AddExperience(const int64 Amount)
{
    if (!HasAuthority() || Amount <= 0) return;
    Experience += Amount;
    while (Experience >= ExperienceToNextLevel())
    {
        Experience -= ExperienceToNextLevel();
        ++Level;
        // Normal class baseline: ten freely allocated points per level.
        UnspentStatPoints += 10;
        OnLevelChanged.Broadcast(Level, UnspentStatPoints);
    }
}

bool AGreedPlayerState::SpendAttributePoint(const EGreedAttribute Attribute)
{
    if (!HasAuthority() || Attribute == EGreedAttribute::Insight) return false;
    if (UnspentStatPoints <= 0) return false;
    ApplyAttributePoint(Attribute);
    --UnspentStatPoints;
    return true;
}

void AGreedPlayerState::RequestSpendAttributePoint(const EGreedAttribute Attribute)
{
    if (HasAuthority()) SpendAttributePoint(Attribute);
    else ServerSpendAttributePoint(Attribute);
}

void AGreedPlayerState::ServerSpendAttributePoint_Implementation(const EGreedAttribute Attribute)
{
    SpendAttributePoint(Attribute);
}

void AGreedPlayerState::ApplyAttributePoint(const EGreedAttribute Attribute)
{
    switch (Attribute)
    {
        case EGreedAttribute::Strength: ++Attributes.Strength; break;
        case EGreedAttribute::Agility: ++Attributes.Agility; break;
        case EGreedAttribute::Intelligence: ++Attributes.Intelligence; break;
        case EGreedAttribute::Vitality: ++Attributes.Vitality; break;
        case EGreedAttribute::Dexterity: ++Attributes.Dexterity; break;
        case EGreedAttribute::Insight: ++Attributes.Insight; break;
    }
}

void AGreedPlayerState::SetPrimaryClass(const FName ClassId, const TArray<FName>& AllowedSkillIds)
{
    if (!HasAuthority()) return;
    PrimaryClass = ClassId;
    CompatibleSkills.Reset();
    for (const FName SkillId : AllowedSkillIds) CompatibleSkills.AddUnique(SkillId);
    for (auto It = Skills.CreateIterator(); It; ++It)
        if (!CompatibleSkills.Contains(It->SkillId)) It.RemoveCurrent();
}

bool AGreedPlayerState::ImproveSkill(const FName SkillId, const int32 Amount)
{
    if (!HasAuthority() || Amount <= 0 || !CompatibleSkills.Contains(SkillId)) return false;
    FGreedSkillState* Skill = Skills.FindByPredicate([SkillId](const FGreedSkillState& Existing){ return Existing.SkillId == SkillId; });
    if (!Skill)
    {
        Skill = &Skills.AddDefaulted_GetRef();
        Skill->SkillId = SkillId;
    }
    Skill->Rank += Amount;
    return true;
}

void AGreedPlayerState::AdvanceSkillCooldowns()
{
    if (!HasAuthority()) return;
    for (FGreedSkillState& Skill:Skills) Skill.CooldownTurns=FMath::Max(0,Skill.CooldownTurns-1);
}

void AGreedPlayerState::RequestImproveSkill(const FName SkillId, const int32 Amount)
{
    if (HasAuthority()) ImproveSkill(SkillId, Amount);
    else ServerImproveSkill(SkillId, Amount);
}

void AGreedPlayerState::ServerImproveSkill_Implementation(const FName SkillId, const int32 Amount)
{
    ImproveSkill(SkillId, Amount);
}

void AGreedPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AGreedPlayerState, Level);
    DOREPLIFETIME(AGreedPlayerState, Experience);
    DOREPLIFETIME(AGreedPlayerState, UnspentStatPoints);
    DOREPLIFETIME(AGreedPlayerState, Gold);
    DOREPLIFETIME(AGreedPlayerState, Mana);
    DOREPLIFETIME(AGreedPlayerState, MaxMana);
    DOREPLIFETIME(AGreedPlayerState, Attributes);
    DOREPLIFETIME(AGreedPlayerState, PrimaryClass);
    DOREPLIFETIME(AGreedPlayerState, ClassRating);
    DOREPLIFETIME(AGreedPlayerState, CompatibleSkills);
    DOREPLIFETIME(AGreedPlayerState, Skills);
}
