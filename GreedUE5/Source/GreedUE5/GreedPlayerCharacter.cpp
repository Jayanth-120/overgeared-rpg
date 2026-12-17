#include "GreedPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GreedCombatComponent.h"
#include "GreedInventoryComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

AGreedPlayerCharacter::AGreedPlayerCharacter()
{
    bReplicates = true;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    bUseControllerRotationYaw = false;
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 340.f;
    CameraBoom->bUsePawnControlRotation = true;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    FollowCamera->bUsePawnControlRotation = false;
    CombatComponent = CreateDefaultSubobject<UGreedCombatComponent>(TEXT("CombatComponent"));
    InventoryComponent = CreateDefaultSubobject<UGreedInventoryComponent>(TEXT("InventoryComponent"));
    BlockoutBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockoutBody"));
    BlockoutBody->SetupAttachment(RootComponent);
    BlockoutBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BlockoutBody->SetRelativeLocation(FVector(0.f, 0.f, -20.f));
    BlockoutBody->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.35f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) BlockoutBody->SetStaticMesh(Cube.Object);
}

void AGreedPlayerCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("MoveForward"), this, &AGreedPlayerCharacter::MoveForward);
    Input->BindAxis(TEXT("MoveRight"), this, &AGreedPlayerCharacter::MoveRight);
    Input->BindAxis(TEXT("Turn"), this, &AGreedPlayerCharacter::Turn);
    Input->BindAxis(TEXT("LookUp"), this, &AGreedPlayerCharacter::LookUp);
    Input->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    Input->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    Input->BindAction(TEXT("Attack"), IE_Pressed, this, &AGreedPlayerCharacter::AttackFromView);
}

void AGreedPlayerCharacter::MoveForward(const float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(FRotationMatrix(FRotator(0.f, Controller->GetControlRotation().Yaw, 0.f)).GetUnitAxis(EAxis::X), Value);
}

void AGreedPlayerCharacter::MoveRight(const float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(FRotationMatrix(FRotator(0.f, Controller->GetControlRotation().Yaw, 0.f)).GetUnitAxis(EAxis::Y), Value);
}

void AGreedPlayerCharacter::Turn(const float Value) { AddControllerYawInput(Value); }
void AGreedPlayerCharacter::LookUp(const float Value) { AddControllerPitchInput(Value); }

void AGreedPlayerCharacter::AttackFromView()
{
    if (!FollowCamera || !CombatComponent) return;
    const FVector Start = FollowCamera->GetComponentLocation();
    const FVector End = Start + FollowCamera->GetForwardVector() * CombatComponent->AttackRange;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(GreedAttack), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.GetActor())
        CombatComponent->Attack(Hit.GetActor());
}
