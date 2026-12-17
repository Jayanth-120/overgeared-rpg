#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GreedTypes.h"
#include "GreedInventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FGreedInventoryChanged);

UCLASS(ClassGroup=(Greed), meta=(BlueprintSpawnableComponent))
class GREEDUE5_API UGreedInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UGreedInventoryComponent();

    UPROPERTY(ReplicatedUsing=OnRep_Inventory, BlueprintReadOnly, Category="Inventory") TArray<FGreedItemInstance> Inventory;
    UPROPERTY(ReplicatedUsing=OnRep_EquippedWeapon, BlueprintReadOnly, Category="Equipment") FGreedItemInstance EquippedWeapon;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory") int32 EnhancementStones = 3;
    UPROPERTY(BlueprintAssignable, Category="Inventory") FGreedInventoryChanged OnInventoryChanged;

    UFUNCTION(BlueprintCallable, Category="Inventory") void AddItem(FGreedItemInstance Item);
    UFUNCTION(BlueprintCallable, Category="Equipment") void EquipItem(int32 InventoryIndex);
    UFUNCTION(BlueprintCallable, Category="Equipment") void EnhanceEquippedItem();
    UFUNCTION(BlueprintPure, Category="Equipment") int32 GetEquippedPower() const;

protected:
    UFUNCTION() void OnRep_Inventory();
    UFUNCTION() void OnRep_EquippedWeapon();
    UFUNCTION(Server, Reliable) void ServerAddItem(FGreedItemInstance Item);
    UFUNCTION(Server, Reliable) void ServerEquipItem(int32 InventoryIndex);
    UFUNCTION(Server, Reliable) void ServerEnhanceEquippedItem();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
