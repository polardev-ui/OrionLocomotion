#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "OrionClimbableInterface.generated.h"

UINTERFACE(BlueprintType)
class UOrionClimbableInterface : public UInterface
{
    GENERATED_BODY()
};

/**
 * Reconstructed climbable contract (evidence: isClimbable/currentClimber/Server_OnClimbActor names).
 * Implement on climbable actors/surfaces.
 */
class ORIONLOCOMOTION_API IOrionClimbableInterface
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Orion|Climb")
    bool IsClimbable() const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Orion|Climb")
    FVector GetClimbAnchorLocation() const;
};
