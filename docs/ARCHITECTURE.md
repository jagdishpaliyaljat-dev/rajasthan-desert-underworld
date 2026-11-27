# RAJASTHAN: THE DESERT UNDERWORLD
## Technical Architecture Specification — Phase 1 Foundation

### 1. Executive Architecture Summary
*Rajasthan: The Desert Underworld* is an open-world action-adventure title built on Unreal Engine 5 (5.4+). The architecture adopts a strict **C++ Core + Blueprint Extensibility** design pattern. Performance-critical game loops, memory management, physics interfaces, and subsystem state machines reside in optimized C++, while UI styling, audio design, animation montages, and visual scripting hooks are exposed to Designers via Blueprint Native Events and Dynamic Multicast Delegates.

```
                                  +------------------------------+
                                  |    URajasthanGameInstance    |
                                  | (Session, Save/Load, Device) |
                                  +--------------+---------------+
                                                 |
         +---------------------------------------+---------------------------------------+
         |                                       |                                       |
+--------v-------------------+         +---------v------------------+         +----------v------------------+
|    ARajasthanGameMode      |         | URajasthanUIManagerSubsys  |         | URajasthanAudioSubsystem    |
| (Rules, Respawn, WorldPart)|         | (Screen Modes, Notifs, HUD)|         | (Vehicular Radio, Soundscape|
+--------+-------------------+         +----------------------------+         +-----------------------------+
         |
+--------v-------------------+         +----------------------------+         +-----------------------------+
|    ARajasthanGameState     |         | URajasthanEconomySubsystem |         | URajasthanMissionSubsystem  |
| (Time of Day, Desert Weather         | (64-bit Cash, Hawala, Trans|         | (Quests, Contracts, Tracker)|
+--------+-------------------+         +----------------------------+         +-----------------------------+
         |
         | Spawns & Possesses
         v
+----------------------------+         +----------------------------+         +-----------------------------+
| ARajasthanPlayerController |         | URajasthanTrafficSubsystem |         | URajasthanPoliceSubsystem   |
| (Enhanced Input & Contexts)|         | (Vehicle Pooling & Culling)|         | (Wanted Stars 0-5, Pursuit) |
+--------+-------------------+         +----------------------------+         +-----------------------------+
         | Possesses
+--------v-------------------+
|    ARajasthanCharacter     | <--------> [URajasthanInventoryComponent]
| (Health, Stamina, Movement)| <--------> [URajasthanVehicleComponent]
+----------------------------+
```

---

### 2. Module Topology & Dependencies
The runtime code is structured under `Source/RajasthanCore/`.
The build rule `RajasthanCore.Build.cs` strictly defines modular dependencies:
- **Core Engine Dependencies**: `Core`, `CoreUObject`, `Engine`, `InputCore`.
- **Gameplay Framework**: `EnhancedInput`, `GameplayTags`, `AIModule`, `NavigationSystem`.
- **Physics & Vehicles**: `ChaosVehicles`, `PhysicsCore`.
- **Interface & UI**: `UMG`, `Slate`, `SlateCore`.
- **Rendering & Profiles**: `RenderCore`, `RHI`, `DeveloperSettings`.

---

### 3. Core Class Breakdown

#### 3.1. Game Instance (`URajasthanGameInstance`)
- Handles game session initialization, native gameplay tag registration, and automatic hardware tier detection.
- Provides asynchronous, non-blocking save/load capabilities (`UGameplayStatics::AsyncSaveGameToSlot`) to eliminate frame stutter during open-world streaming.

#### 3.2. Game Mode & Game State (`ARajasthanGameMode`, `ARajasthanGameState`)
- Configures default pawn (`ARajasthanCharacter`), player controller (`ARajasthanPlayerController`), and HUD (`ARajasthanHUD`).
- `ARajasthanGameState` runs a throttled tick interval (0.5s) to simulate a 48-minute 24-hour day-night cycle and dynamic desert weather states (Clear Day, Heat Haze, Dust/Sandstorm, Starry Night, Rare Monsoon) without eating mobile CPU cycles.

#### 3.3. Player Controller & Enhanced Input (`ARajasthanPlayerController`)
- Implements context-driven input switching:
  - `IMC_OnFoot`: Locomotion, jumping, sprinting, crouching, interacting, combat.
  - `IMC_InVehicle`: Throttle, foot brake, handbrake, steering, vehicular radio.
  - `IMC_Menu`: UI cursor navigation, inventory management, pause menu.
- Native Android detection auto-toggles on-screen touch virtual joysticks and action buttons.

#### 3.4. Character Foundation (`ARajasthanCharacter`)
- SpringArm camera boom with smooth camera lag.
- Health (100) with dynamic 70% damage absorption via Armor vest.
- Stamina system (100) with sprinting drain rate and automatic recovery.
- Direct vehicle entry/exit attachment protocol with collision toggling and controller context handover.

---

### 4. Modular Subsystems

| Subsystem | Scope | Purpose |
| :--- | :--- | :--- |
| `URajasthanTrafficSubsystem` | `UWorldSubsystem` | Distance-based vehicle pooling and culling. Caps active AI vehicles (25 on Android, 100 on PC) to prevent draw-call and memory spikes. |
| `URajasthanPoliceSubsystem` | `UWorldSubsystem` | Heat accumulation and Wanted Level (0 to 5 stars). Tracks crime locations, evasion cool-down, and tactical pursuit stages. |
| `URajasthanMissionSubsystem` | `UGameInstanceSubsystem` | Questline tracking, underworld contract dispatch, objective updates, and completion event broadcasting. |
| `URajasthanEconomySubsystem` | `UGameInstanceSubsystem` | 64-bit integer money manager (`int64 CurrentCash`) preventing floating-point precision flaws. Supports Hawala banking and cash deduction safety checks. |
| `URajasthanAudioSubsystem` | `UGameInstanceSubsystem` | Vehicular radio tuner supporting Rajasthani folk (Sarangi/Dholak), Desi hip-hop, retro classics, and state police dispatch scanner frequencies. |
| `URajasthanUIManagerSubsystem`| `UGameInstanceSubsystem` | Screen transitions, speedometer display, and notification queue. |
| `URajasthanGameUserSettings` | Engine Config | Multi-tier hardware profiles (`Android_Low`, `Android_Mid`, `Android_High`, `PC_High`, `PC_Cinematic`). |

---

### 5. World Partition & Asset Streaming Design
- **Grid Configuration**: Main runtime grid set to `12800` units (128m cell size), loading range set to `25600` units (256m).
- **HLOD Generation**: Hierarchical Level of Detail meshes generated per cell to ensure far-distance visual fidelity on both mobile and desktop.
- **Data Layers**: Divided into:
  - `BaseWorld`: Terrain, roads, major landmarks (Amer fort, Jodhpur clock tower, desert dunes).
  - `Missions`: Encounter actors loaded conditionally via Data Layer activations.
  - `Interiors`: Haveli and underground hideout interiors loaded upon proximity.
