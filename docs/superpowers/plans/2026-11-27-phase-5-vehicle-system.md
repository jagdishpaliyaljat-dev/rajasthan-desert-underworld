# Phase 5: Complete Vehicle & Driving System Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a complete, realistic, Android-optimized vehicle gameplay and driving physics framework for "RAJASTHAN – THE DESERT UNDERWORLD" in Unreal Engine 5.4, covering modular vehicle components, 19 Indian vehicle archetypes (cars, bikes, commercial, emergency), mobile touch controls, damage, fuel, garage customization, dynamic cameras, audio, AI traffic hooks, and an interactive playable mobile drive test.

**Architecture:** The vehicle system is built around `ARajasthanBaseVehicle` which inherits from `APawn` and implements `IRajasthanInteractableInterface`. Subsystems are broken into lightweight actor components: `URajasthanVehiclePhysicsComponent` (tire friction, weight transfer, drift), `URajasthanVehicleEngineComponent` (torque curve, RPM, transmission gearing), `URajasthanVehicleDamageComponent` (collision deform, health, engine fire), `URajasthanVehicleFuelComponent` (capacity, consumption, pump refueling), `URajasthanVehicleCustomizationComponent` (paint, tuning, accessories), and `URajasthanVehicleCameraComponent` (multi-perspective chase, bumper, cockpit). The mobile touch HUD binds directly to vehicle steering, throttle, and braking inputs.

**Architecture Diagram:**

```mermaid
graph TD
    subgraph "Core Vehicle System"
        VBase[ARajasthanBaseVehicle] --> Phys[URajasthanVehiclePhysicsComponent]
        VBase --> Eng[URajasthanVehicleEngineComponent]
        VBase --> Trans[URajasthanVehicleTransmissionComponent]
        VBase --> Dam[URajasthanVehicleDamageComponent]
        VBase --> Fuel[URajasthanVehicleFuelComponent]
        VBase --> Cust[URajasthanVehicleCustomizationComponent]
        VBase --> Cam[URajasthanVehicleCameraComponent]
        VBase --> Interact[URajasthanVehicleInteractionComponent]
    end

    subgraph "Player & Input Integration"
        PlayerChar[APlayerCharacter] -->|Approach & Enter| Interact
        MobileHUD[WBP_VehicleTouchControls] -->|Steer / Throttle / Brake| VBase
        VBase -->|Driver State Changed| PlayerChar
    end

    subgraph "World & Economy Integration"
        PetrolPump[ARajasthanPetrolPump] -->|Refuel Interaction| Fuel
        Fuel -->|Deduct Fuel Cost| Econ[URajasthanEconomySubsystem]
        Cust -->|Save Customization| Save[URajasthanSaveGame]
    end

    subgraph "Phase 6 AI Traffic Hooks"
        AITraffic[URajasthanTrafficSubsystem] -.->|Spawn / Waypoint Navigation| VBase
    end
```

**Tech Stack:** Unreal Engine 5.4, Chaos Vehicles Plugin, C++20, Enhanced Input, CommonUI, WebGL / HTML5 Touch Engine for Android Termux live verification.

**Spec:** Phase 5: Complete Vehicle & Driving System Specification.

## Global Constraints

- Engine: Unreal Engine 5.4 compatible C++ and Chaos Vehicle physics.
- Vehicle Roster: 19 distinct vehicles across Cars (Thar, Scorpio N, Fortuner, Bolero, Swift, Creta, Nexon), Motorcycles (Bullet 350, Classic 350, Duke, Pulsar, Splendor), and Commercial/Utility (Auto-rickshaw, Tractor, City Bus, Truck, Pickup, Police SUV, Ambulance).
- No Copyrighted Logos: Use authentic fictionalized names and model styling (e.g., "Mahindra Thar 4x4 Desert Edition", "Royal Enfield Bullet 350").
- Mobile Performance: Physics sleep when stationary, low-cost collision spheres/boxes, distance-based tick throttling, memory pooling.
- Touch Controls: Left-side steering (wheel or buttons), right-side accelerator, brake/reverse, handbrake, horn, camera switch, vehicle exit.

## Review Focus

1. **Player-Vehicle Handshake:** Does entering a vehicle properly disable the player character's collision and attach it to the driver seat without causing camera glitches or physics crashes?
2. **Surface Friction Differentiating:** Does driving on desert sand feel distinct (lower grip, more sliding) compared to city asphalt and gravel roads?
3. **Transmission & Gearing:** Does automatic transmission switch smoothly through gears (1-5 and Reverse) with appropriate RPM climb and pitch audio?
4. **Fuel & Petrol Pump Flow:** Does running out of fuel stall the engine, and does visiting a petrol pump allow refueling deducted from the player's cash balance?
5. **Mobile Touch Responsiveness:** Are touch steering and pedals responsive with zero multi-touch conflict during simultaneous steering and acceleration?

---

## Tasks

### Task 1: Modular Vehicle Component Architecture
**Files:**
- `Source/RajasthanCore/Vehicles/RajasthanVehicleTypes.h`
- `Source/RajasthanCore/Vehicles/RajasthanBaseVehicle.h`
- `Source/RajasthanCore/Vehicles/RajasthanBaseVehicle.cpp`
- `Source/RajasthanCore/Vehicles/RajasthanVehiclePhysicsComponent.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehiclePhysicsComponent.cpp`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleEngineComponent.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleEngineComponent.cpp`

- [ ] Create `RajasthanVehicleTypes.h` defining vehicle classifications (Car, Motorcycle, Truck, Bus, Tractor, AutoRickshaw), transmission modes, wheel configurations, and performance data structs.
- [ ] Create `ARajasthanBaseVehicle` as the foundation pawn implementing `IRajasthanInteractableInterface`, input actions, and component attachment.
- [ ] Implement `URajasthanVehiclePhysicsComponent` handling longitudinal/lateral forces, tire grip curves, slip angles, drift physics, and surface friction modifiers.
- [ ] Implement `URajasthanVehicleEngineComponent` with realistic torque curves, RPM limits (idle 800 RPM to redline 6500 RPM), horsepower calculation, and automatic/manual gear shifting.

### Task 2: Damage, Fuel, Camera & Customization Components
**Files:**
- `Source/RajasthanCore/Vehicles/RajasthanVehicleDamageComponent.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleDamageComponent.cpp`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleFuelComponent.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleFuelComponent.cpp`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleCameraComponent.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleCameraComponent.cpp`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleCustomizationComponent.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleCustomizationComponent.cpp`

- [ ] Implement `URajasthanVehicleDamageComponent` tracking health, body deformation state, tire blowouts, engine smoke (<30% HP), engine fire (<10% HP), and garage repair.
- [ ] Implement `URajasthanVehicleFuelComponent` managing tank capacity, consumption based on throttle and vehicle weight, low fuel warning, and petrol pump interaction.
- [ ] Implement `URajasthanVehicleCameraComponent` supporting 4 camera views (Chase Close, Chase Far, Hood/Bumper, Cockpit Interior) with smooth pitch/yaw damping.
- [ ] Implement `URajasthanVehicleCustomizationComponent` handling paint colors (Metallic, Matte, Desert Sand), tire types, performance upgrades (Turbo, Suspension, Armor), and save game serialization.

### Task 3: Complete Vehicle Roster & Preset Definitions
**Files:**
- `Source/RajasthanCore/Vehicles/RajasthanVehicleDataAsset.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleDataAsset.cpp`
- `Source/RajasthanCore/Vehicles/RajasthanPetrolPump.h`
- `Source/RajasthanCore/Vehicles/RajasthanPetrolPump.cpp`

- [ ] Implement `URajasthanVehicleDataAsset` with complete specs for all 19 vehicles across Cars (Thar, Scorpio N, Fortuner, Bolero, Swift, Creta, Nexon), Motorcycles (Bullet 350, Classic 350, Duke, Pulsar, Splendor), and Commercial/Utility (Auto-rickshaw, Tractor, City Bus, Truck, Pickup, Police SUV, Ambulance).
- [ ] Implement `ARajasthanPetrolPump` actor with interactive refueling prompt, fuel hose visual, and economy cash deduction.

### Task 4: Player Interaction & Mobile Touch Driving HUD
**Files:**
- `Source/RajasthanCore/UI/RajasthanVehicleTouchControlsWidget.h`
- `Source/RajasthanCore/UI/RajasthanVehicleTouchControlsWidget.cpp`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleInteractionComponent.h`
- `Source/RajasthanCore/Vehicles/RajasthanVehicleInteractionComponent.cpp`

- [ ] Implement `URajasthanVehicleInteractionComponent` handling seamless character transition into driver/passenger seats, door opening animations, and physics ownership transfer.
- [ ] Implement `URajasthanVehicleTouchControlsWidget` providing left-side steering wheel/buttons, right-side accelerator, brake, handbrake, reverse, horn, camera switch, and exit vehicle buttons.

### Task 5: Interactive Mobile Driving Simulator Live App
**Files:**
- `Content/UI/App/vehicle_sim.js`
- `Content/UI/App/index.html` (enhanced vehicle simulator tab)
- `Content/UI/App/ui_styles.css`

- [ ] Create real-time 2D/3D physics vehicle simulator `vehicle_sim.js` with vehicle switching across all 19 vehicles, realistic suspension, drifting, off-road terrain, damage effects, fuel depletion, and petrol pump refueling.
- [ ] Add touch steering wheel, pedal controls, camera toggle, and garage tuning menu to the live interactive app.
- [ ] Integrate procedural Web Audio API engine sounds with dynamic RPM pitch shifting, tire skids, and horn.

### Task 6: Automated Verification, CI/CD & Documentation
**Files:**
- `tests/test_phase5_vehicle_system.py`
- `docs/PHASE5_VEHICLE_SYSTEM.md`

- [ ] Write Python automated test suite `tests/test_phase5_vehicle_system.py` testing physics calculations, gear ratios, fuel consumption, damage scaling, and class hierarchies.
- [ ] Create comprehensive architectural guide `docs/PHASE5_VEHICLE_SYSTEM.md`.
- [ ] Run test suite and verify 100% pass across all phases.
