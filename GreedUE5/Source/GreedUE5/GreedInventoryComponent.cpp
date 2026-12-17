#include "GreedInventoryComponent.h"
#include "Net/UnrealNetwork.h"

UGreedInventoryComponent::UGreedInventoryComponent()
{
    SetIsReplicatedByDefault(true);
    EquippedWeapon.ItemId = TEXT("WornBlade");
    EquippedWeapon.DisplayName = FText::FromString(TEXT("Worn Frontier Blade"));
    EquippedWeapon.Grade = EGreedItemGrade::Normal;
    EquippedWeapon.Power = 2;
}

void UGreedInventoryComponent::AddItem(FGreedItemInstance Item)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) { ServerAddItem(Item); return; }
    Inventory.Add(MoveTemp(Item));
    OnInventoryChanged.Broadcast();
}

void UGreedInventoryComponent::ServerAddItem_Implementation(FGreedItemInstance Item) { AddItem(MoveTemp(Item)); }

void UGreedInventoryComponent::EquipItem(const int32 InventoryIndex)
{
    if (GetOwner() && !GetOwner()->HasAuthority()) { ServerEquipItem(InventoryIndex); return; }
    if (!Inventory.IsValidIndex(InventoryIndex)) return;
    EquippedWeapon = Inventory[InventoryIndex];
    Inventory.RemoveAt(InventoryIndex);
    OnInventoryChanged.Broadcast();
}

void UGreedInventoryComponent::ServerEquipItem_Implementation(const int32 InventoryIndex) { EquipItem(InventoryIndex); }

void UGreedInventoryComponent::EnhanceEquippedItem()
{
    if (GetOwner() && !GetOwner()->HasAuthority()) { ServerEnhanceEquippedItem(); return; }
    if (EnhancementStones <= 0 || EquippedWeapon.Enhancement >= 10) return;
    --EnhancementStones;
    const float GradePenalty = static_cast<uint8>(EquippedWeapon.Grade) * 0.1f;
    const float Chance = FMath::Clamp(0.88f - EquippedWeapon.Enhancement * 0.075f - GradePenalty, 0.08f, 0.88f);
    if (FMath::FRand() <= Chance) ++EquippedWeapon.Enhancement;
    else EquippedWeapon.Enhancement = FMath::Max(0, EquippedWeapon.Enhancement - 3);
    OnInventoryChanged.Broadcast();
}

void UGreedInventoryComponent::ServerEnhanceEquippedItem_Implementation() { EnhanceEquippedItem(); }
int32 UGreedInventoryComponent::GetEquippedPower() const { return EquippedWeapon.Power + EquippedWeapon.Enhancement * 2; }
void UGreedInventoryComponent::OnRep_Inventory() { OnInventoryChanged.Broadcast(); }
void UGreedInventoryComponent::OnRep_EquippedWeapon() { OnInventoryChanged.Broadcast(); }

void UGreedInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UGreedInventoryComponent, Inventory);
    DOREPLIFETIME(UGreedInventoryComponent, EquippedWeapon);
    DOREPLIFETIME(UGreedInventoryComponent, EnhancementStones);
}
