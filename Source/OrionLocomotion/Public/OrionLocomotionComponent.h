#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OrionLocomotionComponent.generated.h"

class ACharacter;
class UCharacterMovementComponent;

/**
 * OrionLocomotion (custom, reconstructed scaffold).
 * Evidence-backed names: inputLeftThruster, inputRightThruster, smallThrusterStrength,
 * maxThrusterSpeed, Server_OnClimbActor, Client_OnClimbedByOther, currentClimber, isClimbable.
 * Math/defaults are custom/tunable (original values not recovered).
 */
UCLASS(ClassGroup=(Orion), meta=(BlueprintSpawnableComponent))
class ORIONLOCOMOTION_API UOrionLocomotionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOrionLocomotionComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster", meta=(ClampMin="0.0", ClampMax="1.0"))
    float inputLeftThruster = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster", meta=(ClampMin="0.0", ClampMax="1.0"))
    float inputRightThruster = 0.0f;

    /** Thrust acceleration at full input (cm/s^2). Tunable. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster", meta=(ClampMin="0.0"))
    float smallThrusterStrength = 1800.0f;

    /** Max speed while thrusting (cm/s). 0 = no clamp. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster", meta=(ClampMin="0.0"))
    float maxThrusterSpeed = 1600.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster")
    bool bConsumeFuel = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster", meta=(ClampMin="0.0", ClampMax="1.0"))
    float ThrusterFuel = 1.0f;

    /** Fuel drained per second at full combined input. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster", meta=(ClampMin="0.0"))
    float ThrusterFuelDrainPerSecond = 0.15f;

    /** Fuel regenerated per second when not thrusting. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orion|Thruster", meta=(ClampMin="0.0"))
    float ThrusterFuelRegenPerSecond = 0.20f;

    UPROPERTY(ReplicatedUsing=OnRep_CurrentClimber, BlueprintReadOnly, Category="Orion|Climb")
    AActor* currentClimber = nullptr;

    UPROPERTY(BlueprintReadOnly, Category="Orion|Climb")
    bool bIsClimbing = false;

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

    UFUNCTION(Server, Reliable)
    void Server_OnClimbActor(AActor* ClimbActor);

    UFUNCTION(Client, Reliable)
    void Client_OnClimbedByOther(AActor* Climber);

protected:
    UFUNCTION()
    void OnRep_CurrentClimber();

    void SetClimbMovementMode(bool bEnable);
    ACharacter* GetOwnerCharacter() const;
    UCharacterMovementComponent* GetOwnerMoveComp() const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Orion|Thruster")
    FVector GetLeftThrusterDirection() const;
    virtual FVector GetLeftThrusterDirection_Implementation() const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Orion|Thruster")
    FVector GetRightThrusterDirection() const;
    virtual FVector GetRightThrusterDirection_Implementation() const;
};
