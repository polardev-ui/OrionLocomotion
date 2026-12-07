# Orion Locomotion (Custom, UE Plugin)

Custom VR locomotion plugin (thrusters + climbing) for Unreal Engine projects.  
Folder kept as `A2_Locomotion` per request; system is named **OrionLocomotion**.

**Important:** This is a reconstruction scaffold based on recovered Orion Drift/A2 evidence, not original source code. Original gameplay math/values were not recovered.

## Install
1. Copy `A2_Locomotion` into your Unreal project’s `Plugins/` folder.
2. Regenerate project files and build.
3. Enable plugin “Orion Locomotion” if needed.
4. Add `UOrionLocomotionComponent` to your Character.
5. Implement `GetLeftThrusterDirection` / `GetRightThrusterDirection` in Blueprint (return hand/controller forward vectors).
6. Bind VR inputs to `SetThrusterInput` (left/right).
7. For climbables, implement `IOrionClimbableInterface` or tag actor `Climbable`.

## Evidence-backed API names
- `inputLeftThruster`, `inputRightThruster`, `smallThrusterStrength`, `maxThrusterSpeed`
- `Server_OnClimbActor`, `Client_OnClimbedByOther`, `currentClimber`, `IsClimbable`

## Testing status
- Code structured as a UE plugin/module (`.uplugin`, `Build.cs`, module + component).
- **Not fully compiled/tested in a running Unreal Editor here** (UE not available in this environment). You’ll need to compile in your UE project and tune TODO values.
