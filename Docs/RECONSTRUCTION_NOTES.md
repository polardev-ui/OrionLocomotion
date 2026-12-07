# Reconstruction Notes

## Evidence used
- Ghidra-analyzed project: `~/Downloads/A2_Scripts/Ghidra_Project/OrionLocomotion`
- Decompiled exports: `~/Downloads/A2_Scripts/Ghidra_Decomp/locomotion/`
- String refs: `~/Downloads/A2_Scripts/Ghidra_Decomp/string_ref_map_deep.txt`

## Confirmed names
- Thruster: `inputLeftThruster`, `inputRightThruster`, `smallThrusterStrength`, `maxThrusterSpeed`
- Climb: `Server_OnClimbActor`, `Client_OnClimbedByOther`, `currentClimber`, `isClimbable`
- Movement modes: `MovementModeChanged`, `K2_OnMovementModeChanged`, `SetMovementMode`, `PrevMovementMode`, `NewMovementMode`, `ReplicatedMovementMode`, `ClientMovementMode`, `ServerMovementMode`, `DefaultLandMovementMode`, `DefaultWaterMovementMode`, `GroundMovementMode`, `CustomMovementMode`

## Missing / unknown (needs manual Ghidra follow-up)
- Actual thrust math (direction source, force vs velocity, damping, cap behavior)
- Fuel consumption/drain exact values and behavior
- Climb attachment math (hand-to-hold constraint, body offset, release conditions)
- Exact custom movement mode IDs
- Full VR hand/controller integration

## Next manual RE step
In Ghidra project, go to strings for `maxThrusterSpeed`/`smallThrusterStrength` and `Server_OnClimbActor`, follow data refs -> property descriptors -> owning class -> virtual functions, then decompile those methods.
