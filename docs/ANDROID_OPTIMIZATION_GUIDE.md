# Android Optimization & Scalability Architecture
## Rajasthan: The Desert Underworld

### 1. Mobile Performance Targets
| Metric | Low-End Android (Helio G99 / Adreno 610) | Mid-Range Android (SD 778G / Dimensity 7200) | Flagship Android (SD 8 Gen 2/3 / Dimensity 9300) |
| :--- | :--- | :--- | :--- |
| **Target FPS** | 30 FPS (stable) | 45 FPS / 30 FPS High | 60 FPS (stable) |
| **Internal Resolution** | 720p (65% scale) | 900p - 1080p (80% scale) | Native 1080p (100% scale) |
| **Draw Calls** | < 800 draw calls / frame | < 1,500 draw calls / frame | < 2,500 draw calls / frame |
| **RAM Footprint** | < 1.8 GB | < 2.5 GB | < 3.8 GB |
| **Shading Model** | Mobile Forward Shading | Mobile Forward Shading | Vulkan Mobile HDR / Forward |
| **Max Active Traffic**| 12 vehicles | 25 vehicles | 45 vehicles |

---

### 2. Critical Mobile Rendering Directives

#### 2.1. Forward Shading & Clustered Reflections
- **Why**: Deferred shading bandwidth cost creates extreme thermal throttling on mobile GPUs (Mali / Adreno).
- **Configuration** in `Config/Android/AndroidEngine.ini`:
  ```ini
  r.Mobile.Forward.EnableClusteredReflections=1
  r.Mobile.AllowDistanceFieldShadows=0
  r.Mobile.DisableVertexFog=1
  r.MobileMSAA=2
  ```

#### 2.2. PSO (Pipeline State Object) Precaching
- **Problem**: Runtime shader compilation causes severe stutter when entering new open-world zones or aiming weapons.
- **Solution**: Enabled PSO precache mode in `DefaultEngine.ini`:
  ```ini
  r.PSOPrecache.Mode=1
  r.ShaderPipelineCache.Enabled=1
  ```
- All materials and Niagara particle shaders are recorded during automated cooking runs.

#### 2.3. Texture Compression & Streaming Pool
- All mobile textures compressed strictly via **ASTC (Adaptive Scalable Texture Compression)**:
  - Albedo / BaseColor: ASTC 6x6 (High quality) or 8x8 (World foliage/dunes).
  - Normal Maps: ASTC 4x4 or 5x5 (High precision vector normalization).
  - Texture Streaming Pool budget configured per tier:
    - Android Low: `400 MB`
    - Android Mid: `750 MB`
    - Android High: `1200 MB`

---

### 3. CPU & Memory Preservation Strategies
1. **Zero High-Frequency Ticking**:
   - `ARajasthanCharacter` only updates stamina depletion during active sprint.
   - `ARajasthanGameState` ticks at `0.5s` intervals (`PrimaryActorTick.TickInterval = 0.5f`).
   - All AI characters (`ARajasthanNPCCharacter`) disable tick entirely (`bCanEverTick = false`) and operate purely through state-change events.
2. **Subsystem Actor Pooling**:
   - `URajasthanTrafficSubsystem` dynamically removes vehicles exceeding distance thresholds (`DespawnRadius = 150m`).
3. **Async Save / Load**:
   - Save game serialization happens on background worker threads without dropping rendering frames.
