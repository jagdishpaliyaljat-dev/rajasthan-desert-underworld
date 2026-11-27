# Phase 5: Complete Vehicle & Driving System Architecture

## Overview
Phase 5 introduces a complete, modular, automotive-grade vehicle physics and mobile touch driving gameplay system for **Rajasthan: The Desert Underworld**, built for Unreal Engine 5.4 with native Android optimization, realistic tire slip/drift mechanics, surface friction modifiers, 19 Indian vehicle archetypes, fuel/damage management, and garage customization.

---

## 1. Modular C++ Architecture

### Base Vehicle Pawn: `ARajasthanBaseVehicle`
Derived from `APawn` and implementing `IRajasthanInteractableInterface`. Contains:
- `USkeletalMeshComponent* VehicleMesh`: Root component simulating physics with optimized collision bounds.
- `UBoxComponent* InteractionTrigger`: Interaction proximity zone.

### Modular Components
1. **`URajasthanVehiclePhysicsComponent`**:
   - Calculates longitudinal and lateral tire forces based on Pacejka-inspired slip-angle curves.
   - Detects drift state when lateral slip exceeds 14 degrees or when handbrake is engaged.
   - Modulates friction dynamically across surfaces:
     - **City Asphalt:** 1.0x grip
     - **Thar Sand Dunes:** 0.55x grip (increased sliding, sand resistance)
     - **Rural Gravel/Dirt:** 0.80x grip
     - **Aravali Rocky Terrain:** 0.70x grip
2. **`URajasthanVehicleEngineComponent`**:
   - Realistic engine torque delivery: $\text{Force} = \text{PeakTorque} \times 45 \times \text{Throttle} \times \text{Direction}$.
   - 5-speed automatic transmission with manual shift override (Reverse, Neutral, 1st to 5th).
   - Dynamic RPM simulation from idle (800 RPM) to redline (6500 RPM) driving pitch-shifted audio.
3. **`URajasthanVehicleDamageComponent`**:
   - Collision impact to damage calculation: $\text{Damage} = (\text{ImpactForce} - 200) \times 0.15$.
   - Damage states:
     - $\le 30\%$ Health: Engine starts smoking.
     - $\le 10\%$ Health: Engine catches fire.
     - $0\%$ Health: Vehicle is totaled, engine stalls.
   - Complete repair functionality.
4. **`URajasthanVehicleFuelComponent`**:
   - Tank capacity (Liters) with realistic consumption scaled by speed, vehicle mass, and idle burn.
   - Fuel empty detection leading to engine stall.
   - Refueling interface compatible with `ARajasthanPetrolPump`.
5. **`URajasthanVehicleCameraComponent`**:
   - 4 selectable camera perspectives:
     - **Chase Close:** 550cm arm, 140cm height.
     - **Chase Far:** 850cm arm, 220cm height.
     - **Hood / Bumper:** Direct front camera.
     - **Cockpit Interior:** Driver eye socket offset (20cm, -35cm, 115cm).
   - Dynamic FOV expansion based on speed ($90^\circ$ to $115^\circ$).
6. **`URajasthanVehicleCustomizationComponent`**:
   - Paint colors: Metallic, Matte, Desert Sand, Rajput Saffron, Citadel Black.
   - Performance tuning tiers: Engine Tune Stage 1–3, Ballistic Armor Plating, Off-Road Lift Suspension.
7. **`URajasthanVehicleInteractionComponent`**:
   - Smooth driver entry: attaches player pawn to driver seat, hides character mesh, disables collision, transfers player controller possession to vehicle pawn.
   - Exit driver seat: places character to the left of the driver door, restores collision and visibility, returns possession to character.

---

## 2. Complete 19-Vehicle Roster

Defined in `URajasthanVehicleDataAsset`:

| Category | Vehicle Model | Top Speed | 0–100 Accel | Mass | Fuel Tank |
|---|---|---|---|---|---|
| **SUV** | Mahindra Thar 4x4 Desert Edition | 165 km/h | 8.2s | 1750 kg | 57 L |
| **SUV** | Mahindra Scorpio N | 180 km/h | 7.8s | 2100 kg | 60 L |
| **SUV** | Toyota Fortuner VIP | 190 km/h | 7.2s | 2250 kg | 80 L |
| **SUV** | Mahindra Bolero Camper | 130 km/h | 12.0s | 1650 kg | 60 L |
| **Sedan** | Maruti Swift Sport | 170 km/h | 8.4s | 920 kg | 37 L |
| **Sedan** | Hyundai Creta SX | 185 km/h | 8.0s | 1380 kg | 50 L |
| **Sedan** | Tata Nexon Turbo | 175 km/h | 8.1s | 1420 kg | 44 L |
| **Motorcycle**| Royal Enfield Bullet 350 | 130 km/h | 9.8s | 195 kg | 13.5 L |
| **Motorcycle**| Royal Enfield Classic 350 | 135 km/h | 9.4s | 195 kg | 13.0 L |
| **Motorcycle**| KTM Duke 390 | 170 km/h | 5.2s | 168 kg | 13.4 L |
| **Motorcycle**| Bajaj Pulsar 220F | 145 km/h | 7.8s | 160 kg | 15.0 L |
| **Motorcycle**| Hero Splendor Plus | 95 km/h | 14.5s | 112 kg | 9.8 L |
| **Commercial**| Bajaj Compact Auto-Rickshaw | 65 km/h | 16.0s | 350 kg | 8.0 L |
| **Commercial**| Mahindra 575 DI Tractor | 40 km/h | 18.0s | 2100 kg | 48 L |
| **Commercial**| Tata Marcopolo City Bus | 90 km/h | 22.0s | 8500 kg | 160 L |
| **Commercial**| Tata Prima 10-Wheeler Truck | 110 km/h | 20.0s | 12000 kg | 350 L |
| **Commercial**| Mahindra Bolero Maxi Truck | 120 km/h | 13.5s | 1850 kg | 55 L |
| **Emergency** | Rajasthan Police Interceptor | 185 km/h | 7.5s | 2150 kg | 65 L |
| **Emergency** | Force Traveller Ambulance | 135 km/h | 14.0s | 3100 kg | 70 L |

---

## 3. Mobile Touch Driving Controls

Implemented in `URajasthanVehicleTouchControlsWidget` ([RajasthanVehicleTouchControlsWidget.h](file:///storage/emulated/0/GTA/Source/RajasthanCore/UI/RajasthanVehicleTouchControlsWidget.h)):
- **Left Side:** Steering buttons (Steer Left, Steer Right) with configurable sensitivity.
- **Right Side:** Large touch pedals for Gas (Accelerator), Brake/Reverse, and Handbrake (Drift).
- **Auxiliary:** Horn button, Camera Perspective Switch, Refuel/Repair, and Exit Vehicle.

---

## 4. Interactive Live Simulator

An interactive driving simulator is integrated into `Content/UI/App/index.html` powered by `Content/UI/App/vehicle_sim.js`:
- Real-time physics canvas simulating tire friction, drifting over sand dunes, and skid marks.
- Live selector for all 19 vehicles.
- Functional petrol pump zone where parking near the station triggers refueling deducted from the in-game cash balance.
