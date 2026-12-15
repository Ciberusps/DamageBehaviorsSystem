# 🗡️ DamageBehaviorsSystem

Complex damage behaviors built from multiple capsule hit registrators, driven by `UDamageBehavior` assets and invoked via `UANS_InvokeDamageBehavior`.

Support: `UE5.4 - UE5.6`

## ✨ Features

- **Damage Behaviors**: Compose attacks from multiple capsules with filtering, per-source activation, payloads, and auto-damage handling.
- **Anim Notify State**: `UANS_InvokeDamageBehavior` to activate/deactivate behaviors over montage windows, with editor preview drawing.
- **Hit Registrators**: `UCapsuleHitRegistrator` capsules supporting ByTrace and ByEntering detection modes, ignore lists, and debug visualization.
- **Sources System**: Evaluate and target multiple sources (e.g., `ThisActor`, `RightHand`, `LeftHand`) via `UDamageBehaviorsSourceEvaluator`.
- **Blueprint Events**: Override behavior decisions in Blueprints (`ProcessHit`, `CanBeAddedToHittedActors`, etc.) or bind to delegates.
- **Settings**: Project settings for trace channel and default source evaluators; debug actors to preview capsules in editor.

## 🚀 Install & ⬆️ Update

### From source (recommended)

```bash
# install as git submodule to your plugins folder
git submodule add https://github.com/Ciberusps/DamageBehaviorsSystem.git ./Plugins/DamageBehaviorsSystem

# to update plugin
git submodule update --remote
```

## 📄 Documentation

> - Components
>   - `UDamageBehaviorsComponent`
> - Behaviors
>   - `UDamageBehavior`
> - Hit Registrators
>   - `UCapsuleHitRegistrator`
> - Anim Notify State
>   - `UANS_InvokeDamageBehavior`
> - Settings
>   - `UDamageBehaviorsSystemSettings`
> - Blueprint Library
>   - `UDamageBehaviorsSystemBlueprintLibrary`

### Transition to gameplay tags

Use `InvokeDamageBehaviorByTag` and `GetDamageBehaviorByTag` for new behaviors. Legacy name functions remain available but deprecated; existing `Description` and notify `Name` values are retained and displayed read-only in the editor. Existing writable Blueprint setters for `Description` are retained; the notify state class is const and its properties are Blueprint read-only.

For hit registrators, assign `DamageBehaviors.HitBox.*` tags to each capsule and select `HitRegistratorTags` for a source. If that selection is non-empty, only exact tag matches are used; legacy capsule names are ignored for that source. If it is empty, legacy name matching remains unchanged. The existing animation-editor preview still uses legacy names until the preview is redesigned.

### Source configuration

`ThisActor` is always available as both the legacy name and `DamageBehaviors.Source.ThisActor`. Add other sources using `SourcesPreset` (`UDBSSourcesDataAsset`) and/or `AdditionalSources` on the component; additional entries take priority over preset entries with the same identity. A definition can carry both a source tag and a legacy name, allowing existing string-based calls to address it. Legacy project-settings evaluators remain enabled by default via `bUseLegacyGlobalEvaluators`.

New `UDBSSourceFinder` classes resolve an actor through their class default object; `LegacyEvaluatorClass` can also be used as a CDO-based adapter. Existing global evaluators continue to work. A source actor can implement `UDamageBehaviorsInterface::ResolveDamageBehaviorsComponent` to redirect component lookup; without a usable result, lookup falls back to the actor's component.

Use `InvokeDamageBehaviorByTagFromSources` or the notify's `TargetSourceTags` for tag-based source selection. A nonempty `TargetSourceTags` replaces `TargetSources`; otherwise the existing name-based selection remains in use. Empty source selections target `ThisActor`. When equipment changes during a forwarded window, the end call closes the originally opened behavior; the new equipment is picked up on the next window, not automatically during the current one. Capsule sources are refreshed when a new window opens through the component. Animation-editor preview remains on the legacy path until its redesign.

In a behavior's **Hit Registrators to Activate** row, **Effective Source** lists the component's available sources. Selecting one updates both identifiers without changing the configured hit registrators. A global legacy evaluator with no explicit `SourceTag` also accepts `DamageBehaviors.Source.<SourceName>` if that tag is registered by the project. Repeated End calls for a recorded window do not reach newly equipped actors.

### `UDamageBehaviorsComponent`

Attach to an actor to host and control `UDamageBehavior` instances.

- **Properties**
  - `DamageBehaviors` (Instanced): list of behaviors, identified by gameplay tags.

- **Delegates**
  - `OnHitAnything(DamageBehavior, DamageBehaviorName, HitRegistratorHitResult, CapsuleHitRegistrator, Payload)`

- **Key Functions**
  - `InvokeDamageBehavior(Name, bShouldActivate, DamageBehaviorsSourcesToUse, Payload)`
  - `GetDamageBehavior(Name)`
  - `GetDamageBehaviors()`

Usage: Place capsules (`UCapsuleHitRegistrator`) on your actor or its equipment, configure sources (e.g., `ThisActor`, `RightHand`, `LeftHand`), and call `InvokeDamageBehavior` to start/stop windows.

### `UDamageBehavior`

Defines how hits are detected and processed while active.

- **Fields**
  - `Tags`: gameplay tags used to identify the behavior. `Description` is the legacy name.
  - `HitDetectionSettings`: `EDamageBehaviorHitDetectionType` = `ByTrace` or `ByEntering`, plus overlap options and collision profile for entering mode.
  - `bAutoHandleDamage`: auto call into your damage pipeline (AI-friendly).
  - `bInvokeDamageBehaviorOnStart`: utility for ability-driven flows.
  - `bAttachEnemiesToCapsuleWhileActive`: optional attach behavior during active window.
  - `HitRegistrators to Activate`: per-source capsule tag selection, with a legacy name fallback.
  - `Comment`: free text.

- **Blueprint Events**
  - `MakeActive(bShouldActivate, Payload)`
  - `ProcessHit(HitRegistratorHitResult, CapsuleHitRegistrator, inout Payload_Out) -> bool`
  - `CanBeAddedToHittedActors(HitRegistratorHitResult, CapsuleHitRegistrator) -> bool`
  - `GetHitTarget(HitActor, HitRegistratorHitResult, CapsuleHitRegistrator) -> AActor*`
  - `AddHittedActor(Actor, bCanBeAttached, bAddAttachedActorsToActorAlso)`
  - `ClearHittedActors()`

- **Delegates**
  - `OnHitRegistered(HitRegistratorHitResult, DamageBehavior, CapsuleHitRegistrator, Payload)`

Behavior lifecycle: when activated, it enables configured capsules by Source; hits are filtered (deduped per target) and surfaced via delegate or `ProcessHit`.

### `UCapsuleHitRegistrator`

Capsule component that registers hits for behaviors.

- **Key Functions**
  - `SetIsHitRegistrationEnabled(bEnabled, HitDetectionSettings)`
  - `AddActorsToIgnoreList(Actors)`

- **Delegate**
  - `OnHitRegistered(HitRegistratorHitResult, CapsuleHitRegistrator)`

Hit modes:

- `ByTrace`: traces along movement each tick.
- `ByEntering`: uses overlaps; supports `bCheckOverlappingActorsOnStart` and a configurable `CollisionProfileName` (e.g. `VolumeHitRegistrator`).

### `UANS_InvokeDamageBehavior`

Anim notify state to open/close behavior windows.

- `Tag`: behavior tag to invoke. `Name` is retained for legacy assets.
- `TargetSources`: legacy map of SourceName -> enabled; if none are enabled, defaults to `ThisActor`.
- `TargetSourceTags`: source tags; when nonempty, replaces `TargetSources`.
- `Payload`: `FInstancedStruct` passed into behavior for custom data.

Editor Preview: in Animation editors the notify can spawn configured DebugActors and draw capsules for fast authoring.

### `UDamageBehaviorsSystemSettings`

Project Settings -> `DamageBehaviorsSystemSettings`:

- `HitRegistratorsTraceChannel`: channel to trace in `ByTrace` mode.
- `DamageBehaviorsSourcesEvaluators`: list of `UDamageBehaviorsSourceEvaluator` classes to provide actors per source name.
- `DebugActors`: per-mesh list of debug actors for editor preview.
- `Fallback Debug Mesh`: debug actors used when no specific mesh entry exists.

### `UDamageBehaviorsSystemBlueprintLibrary`

- `GetTopmostAttachedActor(Actor) -> Actor*`: utility used in target resolution.

## 💡 Use

1) Add `UDamageBehaviorsComponent` to your character/weapon blueprint.
2) Add `UDamageBehavior` entries in `DamageBehaviors` and configure:
   - Tags and HitDetectionSettings
   - HitRegistrators to Activate per Source (matching tags, or legacy component names if tags are empty)
3) Place `UCapsuleHitRegistrator` components on your actor/equipment and set their collision profile.
4) In your attack montage, add `UANS_InvokeDamageBehavior` spanning the hit window and set `Tag` + `TargetSources`.
5) Optionally handle `OnHitAnything` on the component or `OnHitRegistered` on the behavior to apply damage/effects.

Tips:

- If no `TargetSources` are specified, the system uses `ThisActor`.
- Use payload to pass per-attack parameters (e.g., damage scalars, tags).

## 🧪 Debugging

- Enable capsules visualization via project settings `DebugActors` and `Fallback Debug Mesh`.
- `UCapsuleHitRegistrator` will draw traces/overlaps when the debug cvar is enabled.
- Common checks:
  - Ensure capsule collision profile allows overlaps/hits for the chosen channel.
  - Verify `HitRegistrators to Activate` names match actual component names.
  - Confirm `TargetSources` are enabled for your notify instance.

## 🧩 Notes

- The plugin registers a runtime module `DamageBehaviorsSystem` and an editor module `DBSEditor`.
- Integrates well with GameplayAbilities for ability-driven attack windows.


TODO:

- debug actors presets - for Sword + Shield, Axe + Shiled quick swap
- debug actors presets that works by Animation name, e.g. for sword anim s Sword + Shield, for axe - Axe + shield
- when we pause in ANS it should show CapsuleHitRegistrator shapes
- split DamageBehaviorsSystemSettings, DebugActors should be in separate settings for EditorOnly

- move Debug from ANS to DBSEditor module completly
