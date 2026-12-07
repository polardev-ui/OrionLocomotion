#include "OrionLocomotionComponent.h"
#include "OrionClimbableInterface.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"

// OrionLocomotion: custom reconstruction (not original source).
// Math is tunable and intentionally simple/stable.

UOrionLocomotionComponent::UOrionLocomotionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    SetIsReplicatedByDefault(true);
}

void UOrionLocomotionComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UOrionLocomotionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UOrionLocomotionComponent, currentClimber);
}

ACharacter* UOrionLocomotionComponent::GetOwnerCharacter() const
{
    return Cast<ACharacter>(GetOwner());
}

UCharacterMovementComponent* UOrionLocomotionComponent::GetOwnerMoveComp() const
{
    if (ACharacter* C = GetOwnerCharacter())
    {
        return C->GetCharacterMovement();
    }
    return nullptr;
}

void UOrionLocomotionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (DeltaTime <= 0.0f) return;

    // Fuel regen when not thrusting.
    const float CombinedInput = FMath::Clamp(inputLeftThruster, 0.0f, 1.0f) + FMath::Clamp(inputRightThruster, 0.0f, 1.0f);
    if (bConsumeFuel && CombinedInput <= KINDA_SMALL_NUMBER)
    {
        ThrusterFuel = FMath::Clamp(ThrusterFuel + ThrusterFuelRegenPerSecond * DeltaTime, 0.0f, 1.0f);
    }

    ApplyThrusterForce(DeltaTime);
}

void UOrionLocomotionComponent::SetThrusterInput(bool bLeft, float Value)
{
    const float Clamped = FMath::Clamp(Value, 0.0f, 1.0f);
    if (bLeft)
    {
        inputLeftThruster = Clamped;
    }
    else
    {
        inputRightThruster = Clamped;
    }
}

bool UOrionLocomotionComponent::IsClimbable(AActor* Target) const
{
    if (!IsValid(Target)) return false;

    if (Target->GetClass()->ImplementsInterface(UOrionClimbableInterface::StaticClass()))
    {
        return IOrionClimbableInterface::Execute_IsClimbable(Target);
    }

    // Fallback for quick setup.
    return Target->ActorHasTag(FName("Climbable"));
}

void UOrionLocomotionComponent::ApplyThrusterForce(float DeltaTime)
{
    UCharacterMovementComponent* Move = GetOwnerMoveComp();
    if (!Move || bIsClimbing) return;

    const float Left = FMath::Clamp(inputLeftThruster, 0.0f, 1.0f);
    const float Right = FMath::Clamp(inputRightThruster, 0.0f, 1.0f);
    if (Left <= KINDA_SMALL_NUMBER && Right <= KINDA_SMALL_NUMBER) return;
    if (bConsumeFuel && ThrusterFuel <= 0.0f) return;

    FVector ThrustAccel = FVector::ZeroVector;
    if (Left > KINDA_SMALL_NUMBER)
    {
        ThrustAccel += GetLeftThrusterDirection().GetSafeNormal() * (Left * smallThrusterStrength);
    }
    if (Right > KINDA_SMALL_NUMBER)
    {
        ThrustAccel += GetRightThrusterDirection().GetSafeNormal() * (Right * smallThrusterStrength);
    }

    if (ThrustAccel.IsNearlyZero()) return;

    // Integrate acceleration into velocity.
    FVector NewVelocity = Move->Velocity + (ThrustAccel * DeltaTime);

    // Clamp speed if needed.
    if (maxThrusterSpeed > 0.0f)
    {
        const float Speed = NewVelocity.Size();
        if (Speed > maxThrusterSpeed)
        {
            NewVelocity = NewVelocity.GetSafeNormal() * maxThrusterSpeed;
        }
    }

    Move->Velocity = NewVelocity;

    if (bConsumeFuel)
    {
        const float Drain = ((Left + Right) * 0.5f) * ThrusterFuelDrainPerSecond * DeltaTime;
        ThrusterFuel = FMath::Clamp(ThrusterFuel - Drain, 0.0f, 1.0f);
    }
}

void UOrionLocomotionComponent::TryBeginClimb(AActor* ClimbActor)
{
    if (!IsClimbable(ClimbActor)) return;
    Server_OnClimbActor(ClimbActor);
}

void UOrionLocomotionComponent::Server_OnClimbActor_Implementation(AActor* ClimbActor)
{
    if (!IsClimbable(ClimbActor)) return;

    currentClimber = ClimbActor;
    bIsClimbing = true;
    SetClimbMovementMode(true);

    // Evidence: server notifies client via this RPC.
    if (AActor* Owner = GetOwner())
    {
        Client_OnClimbedByOther(Owner);
    }
}

void UOrionLocomotionComponent::Client_OnClimbedByOther_Implementation(AActor* Climber)
{
    // TODO: hook hand pose/animation/audio/VFX.
    bIsClimbing = (currentClimber != nullptr);
}

void UOrionLocomotionComponent::OnRep_CurrentClimber()
{
    bIsClimbing = (currentClimber != nullptr);
    SetClimbMovementMode(bIsClimbing);
}

void UOrionLocomotionComponent::EndClimb()
{
    if (GetOwner() && GetOwner()->HasAuthority())
    {
        currentClimber = nullptr;
    }
    bIsClimbing = false;
    SetClimbMovementMode(false);
}

void UOrionLocomotionComponent::SetClimbMovementMode(bool bEnable)
{
    UCharacterMovementComponent* Move = GetOwnerMoveComp();
    if (!Move) return;

    if (bEnable)
    {
        Move->StopMovementImmediately();
        Move->SetMovementMode(MOVE_Flying);
        Move->GravityScale = 0.0f;
    }
    else
    {
        Move->GravityScale = 1.0f;
        Move->SetMovementMode(MOVE_Falling);
    }
}

FVector UOrionLocomotionComponent::GetLeftThrusterDirection_Implementation() const
{
    if (const ACharacter* C = GetOwnerCharacter())
    {
        // Fallback: slightly left-forward. Replace in BP with hand/controller direction.
        return (C->GetActorForwardVector() - C->GetActorRightVector() * 0.2f).GetSafeNormal();
    }
    return FVector::ForwardVector;
}

FVector UOrionLocomotionComponent::GetRightThrusterDirection_Implementation() const
{
    if (const ACharacter* C = GetOwnerCharacter())
    {
        // Fallback: slightly right-forward. Replace in BP with hand/controller direction.
        return (C->GetActorForwardVector() + C->GetActorRightVector() * 0.2f).GetSafeNormal();
    }
    return FVector::ForwardVector;
}
