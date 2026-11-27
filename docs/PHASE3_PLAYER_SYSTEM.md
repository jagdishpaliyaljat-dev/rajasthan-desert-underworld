# Phase 3: Complete Player Character System
## Technical & Mobile Optimization Manual
**Project**: *RAJASTHAN: THE DESERT UNDERWORLD*  
**Platform**: Android-First Open World (with PC Cinematic Scalability)

---

### 1. Protagonist Architecture: Modular Separation of Concerns

To guarantee long-term scalability and reuse for upcoming NPC factions, cartel henchmen, and police officers, all gameplay functionality is split into focused, single-responsibility `UActorComponent` classes rather than a monolithic Character class:

```
                          +------------------------+
                          |   APlayerCharacter     |
                          | (ARajasthanCharacter)  |
                          +-----------+------------+
                                      |
         +----------------------------+----------------------------+
         |                            |                            |
+--------v-------------------+ +------v-------------------+ +------v-------------------+
| UPlayerMovementComponent   | | UPlayerHealthComponent   | | UPlayerStaminaComponent  |
| - Multi-gait (Walk/Sprint) | | - 70% Armor absorption   | | - Sprint energy drain    |
| - Speed interpolation      | | - Passive out-of-combat  | | - Exhaustion lockout     |
| - Ground friction tuning   | |   health regeneration    | | - Jump stamina cost      |
+----------------------------+ +--------------------------+ +--------------------------+
         |                            |                            |
+--------v-------------------+ +------v-------------------+ +------v-------------------+
| UPlayerCameraComponent     | | UPlayerInteractionComp   | | UPlayerCustomizationComp |
| - Anti-clipping sphere     | | - IRajasthanInteractable | | - Leader Pose skeletal   |
| - Indoor/Outdoor auto-zoom | | - Contextual prompt text | |   mesh synchronization   |
| - Touch yaw/pitch damping  | | - Throttled 6Hz sweep    | | - Dynamic color tinting  |
+----------------------------+ +--------------------------+ +--------------------------+
         |                            |                            |
+--------v-------------------+ +------v-------------------+ +------v-------------------+
| UMobileInputComponent      | | UCharacterAnimationComp  | | URajasthanAnimInstance   |
| - Analog joystick math     | | - Action montages        | | - 2D Blend Space feeds   |
| - Camera swipe scaling     | | - Enter/Exit vehicle     | | - GroundSpeed, Direction |
| - Multi-touch tracking     | | - Melee & hit reactions  | | - InVehicle/Falling flags|
+----------------------------+ +--------------------------+ +--------------------------+
```

---

### 2. Protagonist Visual Design & Traditional Rajasthani Customization

The protagonist represents a gritty, athletic Indian male shaped by the harsh Thar desert underworld.

#### Modular Skeletal Mesh Synchronization (`SetLeaderPoseComponent`):
Rather than running expensive bone transformations for each piece of clothing, UE5's `SetLeaderPoseComponent` is utilized. All modular parts share the Base Body's skeleton at **zero additional CPU animation cost**:
1. **Base Body**: Full-body human mesh with realistic proportions and warm wheatish/olive skin tone (`FLinearColor(0.72, 0.52, 0.40)`).
2. **Hair & Facial Hair**: Classic groomed fade and traditional curved Rajasthani mustache.
3. **Headwear (Safa / Pagri)**:
   - Jodhpuri Safa (Festive / Royal Marwar style).
   - Mewari Pagri (Traditional structured turban).
4. **Outfits**:
   - `ModernCasual`: Fitted denim jeans and unbuttoned cotton shirt.
   - `MarwarTraditional`: Handloom kurta, pleated dhoti, and embroidered mojari slippers.
   - `DesertSmuggler`: Dust-resistant cargo trousers, leather utility vest, and keffiyeh scarf.
   - `UnderworldFormal`: High-collared silk Bandhgala suit for syndicate meetings.
5. **Material Dynamic Color Swatches**:
   - Kesariya (Desert Saffron): `FLinearColor(0.85, 0.35, 0.15)`
   - Royal Marwar Navy: `FLinearColor(0.08, 0.15, 0.45)`
   - Thar Dune Khaki: `FLinearColor(0.76, 0.65, 0.48)`
   - Crimson Syndicate: `FLinearColor(0.65, 0.05, 0.08)`

---

### 3. Android Mobile Touch Controls

The on-screen control interface (`URajasthanTouchControlsWidget`) is built specifically for smartphones:

#### 3.1. Left Screen Region: Dynamic Virtual Joystick
- **Placement**: Bottom-left quadrant (`LocalTouchPos.X < ScreenSize.X * 0.45`).
- **Dynamic Anchoring**: The joystick base centers wherever the player places their left thumb.
- **Deadzone & Scaling**:
  - `JoystickDeadZone = 0.12`: Prevents accidental drifting from thumb micro-movements.
  - Linear re-scaling between deadzone (0.12) and max radius (120 px) delivers smooth analog walking, jogging, and fast walking.
  - Pushing past `0.85` (85%) automatically engages sprinting if stamina is available.

#### 3.2. Right Screen Region: Camera Swipe Zone
- **Placement**: Upper-right quadrant (`LocalTouchPos.X > ScreenSize.X * 0.50`).
- **Touch Tracking**: Tracks multi-touch swipe deltas without interfering with button taps.
- **Sensitivity**: Pitch and Yaw sensitivity tuned separately (`Yaw = 1.0`, `Pitch = 0.85`, inverted Y for natural looking).

#### 3.3. Right Action Buttons:
- **Jump**: Tap to jump (consumes 10 stamina).
- **Crouch**: Toggle crouch / low-profile stance.
- **Action / Attack**: Contextual melee punch or weapon fire.
- **Interact**: Dynamic button that illuminates and displays prompt text whenever an interactable actor enters range (e.g., *"Drive Thar SUV"*, *"Talk to Bhairon Singh"*, *"Open Gateway"*).

#### 3.4. Safe-Area & Aspect Ratio Compatibility:
- Anchored to UMG Safe Zones to prevent overlap with camera punch-holes, dynamic islands, or rounded screen corners on modern 19.5:9 and 20:9 devices.

---

### 4. Advanced Anti-Clipping Third-Person Camera

- **Anti-Clipping Sphere Probe**: `SpringArm->ProbeSize = 14.0f` performs multi-point ray/sphere sweeps against Haveli walls, temple archways, and sandstone rocks.
- **Indoor Proximity Transition**: Smoothly interpolates target arm length from `350 cm` (outdoor wide view) down to `180 cm` (indoor close-quarters) when entering interior spaces.
- **Damped Camera Lag**: Configured with `CameraLagSpeed = 12.0` and `CameraRotationLagSpeed = 16.0` to eliminate motion sickness on handheld screens while keeping character motion responsive.

---

### 5. Multi-Gait Movement & Animation Blend System

`UPlayerMovementComponent` coordinates with `URajasthanAnimInstance` across 8 distinct states:
1. **Idle**: Rest pose with natural breathing cycle.
2. **Walk** (200 cm/s): Precision foot movement.
3. **FastWalk** (350 cm/s): Crowded bazaar navigation.
4. **Run** (520 cm/s): Standard locomotion speed.
5. **Sprint** (760 cm/s): Maximum speed, draining 14 stamina/sec.
6. **Crouch Walk** (180 cm/s): Stealth navigation behind desert cover.
7. **Swim** (250 cm/s): Canal / lake water navigation foundation.
8. **Climb / Mantle** (150 cm/s): Scaling walls and container obstacles.

---

### 6. Universal Interaction & Vehicle Entry/Exit Pipeline

All interactable world actors implement `IRajasthanInteractableInterface`:
1. `PlayerInteractionComponent` scans forward in a 250 cm cone using a lightweight 40 cm sphere sweep.
2. When hitting an interactable (e.g. `URajasthanVehicleComponent`), it queries `GetInteractionPrompt()`.
3. The prompt is instantly forwarded to `URajasthanTouchControlsWidget` for display.
4. Tapping the Interact button triggers `InitiateEnterVehicle()`:
   - Plays `EnterVehicleDriver` montage.
   - Attaches character to the vehicle seat socket.
   - Disables character collision and switches PlayerController to `IMC_InVehicle`.
   - On exit, reverses the procedure, positioning character cleanly outside driver door.

---

### 7. Mobile Optimization Safeguards

| Feature | Implementation Pattern | Mobile Benefit |
| :--- | :--- | :--- |
| **Skeletal Meshes** | `SetLeaderPoseComponent` | Eliminates duplicated skeletal bone transforms across 6 body meshes. |
| **Component Ticking** | Throttled / Event-Driven | `PlayerHealthComponent` ticks at `0.2s` (5 Hz); `PlayerInteractionComponent` ticks at `0.15s` (6.6 Hz); `MobileInputComponent` and `CustomizationComponent` have tick disabled. |
| **Material Shaders** | Dynamic Parameter Tints | Single master mobile material with color vector parameters replaces multiple heavy textures. |
| **Memory Allocation** | Zero unnecessary heap allocs | Uses pre-allocated cached references and lightweight interface dispatch. |
