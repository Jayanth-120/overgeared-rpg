#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GreedPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UGreedCombatComponent;
class UGreedInventoryComponent;
class UInputComponent;
class UStaticMeshComponent;

UCLASS()
class GREEDUE5_API AGreedPlayerCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AGreedPlayerCharacter();
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") TObjectPtr<UGreedCombatComponent> CombatComponent;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Inventory") TObjectPtr<UGreedInventoryComponent> InventoryComponent;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype") TObjectPtr<UStaticMeshComponent> BlockoutBody;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void AttackFromView();
};
