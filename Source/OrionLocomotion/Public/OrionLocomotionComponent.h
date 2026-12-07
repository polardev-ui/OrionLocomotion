#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OrionLocomotionComponent.generated.h"

class ACharacter;
class UCharacterMovementComponent;

/**
 * BEST-EFFORT RECONSTRUCTION (NOT ORIGINAL A2 SOURCE).
 * Evidence-backed names: inputLeftThruster, inputRightThruster, smallThrusterStrength,
 * maxThrusterSpeed, Server_OnClimbActor, Client_OnClimbedByOther, currentClimber, isClimbable.
 * All gameplay math/defaults marked TODO must be tuned from in-game behavior or deeper RE.
 */
UCLASS(ClassGroup=(A2), meta=(BlueprintSpawnableComponent))
class ORIONLOCOMOTION_API UOrionLocomotionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOrionLocomotionComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // --- Thruster inputs (recovered names) ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster")
    float inputLeftThruster = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster")
    float inputRightThruster = 0.0f;

    // --- Thruster tuning (recovered names) ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster")
    float smallThrusterStrength = 2500.0f; // TODO: unknown original value

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster")
    float maxThrusterSpeed = 1200.0f; // TODO: unknown original value

    // Optional fuel (evidence: RTPC_ThrusterFuelEmpty exists)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster")
    float ThrusterFuel = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster")
    float ThrusterFuelDrainPerSecond = 0.1f; // TODO

    // --- Climb state (recovered names) ---
    UPROPERTY(ReplicatedUsing=OnRep_CurrentClimber, BlueprintReadOnly, Category="Orion|Climb")
    AActor* currentClimber = nullptr;

    UPROPERTY(BlueprintReadOnly, Category="Orion|Climb")
    bool bIsClimbing = false;

    // Local check (name evidenced as isClimbable)
    UFUNCTION(BlueprintCallable, Category="Orion|Climb")
    bool IsClimbable(AActor* Target) const;

    UFUNCTION(BlueprintCallable, Category="Orion|Thruster")
    void SetThrusterInput(bool bLeft, float Value);

    UFUNCTION(BlueprintCallable, Category="Orion|Thruster")
    void ApplyThrusterForce(float DeltaTime);

    UFUNCTION(BlueprintCallable, Category="Orion|Climb")
    void TryBeginClimb(AActor* ClimbActor);

    UFUNCTION(BlueprintCallable, Category="Orion|Climb")
    void EndClimb();

    // RPC names recovered from A2 init decompile
    UFUNCTION(Server, Reliable)
    void Server_OnClimbActor(AActor* ClimbActor);

    UFUNCTION(Client, Reliable)
    void Client_OnClimbedByOther(AActor* Climber);

protected:
    UFUNCTION()
    void OnRep_CurrentClimber();

    void SetA2MovementModeClimb(bool bEnable);
    ACharacter* GetOwnerCharacter() const;
    UCharacterMovementComponent* GetOwnerMoveComp() const;

    // Direction hooks: wire these to VR hand/controller components in BP or code.
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Orion|Thruster")
    FVector GetLeftThrusterDirection() const;
    virtual FVector GetLeftThrusterDirection_Implementation() const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Orion|Thruster")
    FVector GetRightThrusterDirection() const;
    virtual FVector GetRightThrusterDirection_Implementation() const;
};
