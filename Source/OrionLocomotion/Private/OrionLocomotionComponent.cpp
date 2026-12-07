#include "OrionLocomotionComponent.h"
#include "OrionClimbableInterface.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"

// BEST-EFFORT RECONSTRUCTION (NOT ORIGINAL A2 SOURCE).
// Original math/state logic was not recovered from the stripped binary.

UOrionLocomotionComponent::UOrionLocomotionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    SetIsReplicatedByDefault(true);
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
    if (ACharacter* C = GetOwnerCharacter()) return C->GetCharacterMovement();
    return nullptr;
}

void UOrionLocomotionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    ApplyThrusterForce(DeltaTime);
}

void UOrionLocomotionComponent::SetThrusterInput(bool bLeft, float Value)
{
    const float Clamped = FMath::Clamp(Value, 0.0f, 1.0f);
    if (bLeft) inputLeftThruster = Clamped; else inputRightThruster = Clamped;
}

bool UOrionLocomotionComponent::IsClimbable(AActor* Target) const
{
    if (!Target) return false;
    if (Target->GetClass()->ImplementsInterface(UOrionClimbableInterface::StaticClass()))
    {
        return IOrionClimbableInterface::Execute_IsClimbable(Target);
    }
    // TODO: original A2 likely used tags/components/surface checks.
    return Target->ActorHasTag(FName("Climbable"));
}

void UOrionLocomotionComponent::ApplyThrusterForce(float DeltaTime)
{
    ACharacter* OwnerChar = GetOwnerCharacter();
    UCharacterMovementComponent* Move = GetOwnerMoveComp();
    if (!OwnerChar || !Move) return;
    if (bIsClimbing) return; // TODO: original behavior unknown.

    if (ThrusterFuel <= 0.0f) return;

    const FVector LeftDir = GetLeftThrusterDirection().GetSafeNormal();
    const FVector RightDir = GetRightThrusterDirection().GetSafeNormal();

    FVector ThrustAccel = FVector::ZeroVector;
    if (inputLeftThruster > 0.0f)  ThrustAccel += LeftDir  * (inputLeftThruster  * smallThrusterStrength);
    if (inputRightThruster > 0.0f) ThrustAccel += RightDir * (inputRightThruster * smallThrusterStrength);

    if (!ThrustAccel.IsNearlyZero())
    {
        // TODO: original may apply force differently (launch, velocity add, custom movement mode).
        Move->Velocity += ThrustAccel * DeltaTime;

        const float Speed = Move->Velocity.Size();
        if (maxThrusterSpeed > 0.0f && Speed > maxThrusterSpeed)
        {
            Move->Velocity = Move->Velocity.GetSafeNormal() * maxThrusterSpeed;
        }

        const float Drain = (inputLeftThruster + inputRightThruster) * 0.5f * ThrusterFuelDrainPerSecond * DeltaTime;
        ThrusterFuel = FMath::Max(0.0f, ThrusterFuel - Drain);
        // TODO: drive RTPC_ThrusterFuelEmpty / thruster SFX/VFX.
    }
}

void UOrionLocomotionComponent::TryBeginClimb(AActor* ClimbActor)
{
    if (!IsClimbable(ClimbActor)) return;
    // Evidence shows Server_OnClimbActor RPC exists.
    Server_OnClimbActor(ClimbActor);
}

void UOrionLocomotionComponent::Server_OnClimbActor_Implementation(AActor* ClimbActor)
{
    if (!IsClimbable(ClimbActor)) return;
    currentClimber = ClimbActor;
    bIsClimbing = true;
    SetA2MovementModeClimb(true);
    // Evidence shows Client_OnClimbedByOther RPC exists.
    Client_OnClimbedByOther(GetOwner());
}

void UOrionLocomotionComponent::Client_OnClimbedByOther_Implementation(AActor* Climber)
{
    // TODO: local feedback/animation/hand state.
    bIsClimbing = (currentClimber != nullptr);
}

void UOrionLocomotionComponent::OnRep_CurrentClimber()
{
    bIsClimbing = (currentClimber != nullptr);
    SetA2MovementModeClimb(bIsClimbing);
}

void UOrionLocomotionComponent::EndClimb()
{
    currentClimber = nullptr;
    bIsClimbing = false;
    SetA2MovementModeClimb(false);
}

void UOrionLocomotionComponent::SetA2MovementModeClimb(bool bEnable)
{
    UCharacterMovementComponent* Move = GetOwnerMoveComp();
    if (!Move) return;

    // Evidence: movement mode changes exist (SetMovementMode/CustomMovementMode/K2_OnMovementModeChanged).
    // TODO: original used a specific custom mode.
    if (bEnable)
    {
        Move->SetMovementMode(MOVE_Custom, 1); // custom climb mode placeholder
        Move->StopMovementImmediately();
    }
    else
    {
        Move->SetMovementMode(MOVE_Falling);
    }
}


FVector UOrionLocomotionComponent::GetLeftThrusterDirection_Implementation() const
{
    if (const ACharacter* C = GetOwnerCharacter())
    {
        // Fallback: left side of owner forward/up. Replace in BP with hand/controller direction.
        return (C->GetActorForwardVector() - C->GetActorRightVector() * 0.2f).GetSafeNormal();
    }
    return FVector::ForwardVector;
}

FVector UOrionLocomotionComponent::GetRightThrusterDirection_Implementation() const
{
    if (const ACharacter* C = GetOwnerCharacter())
    {
        // Fallback: right side of owner forward/up. Replace in BP with hand/controller direction.
        return (C->GetActorForwardVector() + C->GetActorRightVector() * 0.2f).GetSafeNormal();
    }
    return FVector::ForwardVector;
}
