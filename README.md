# RAJASTHAN: THE DESERT UNDERWORLD
*A AAA Open-World Action Adventure Title set in the Untamed Badlands and Underworld syndicates of Rajasthan.*

---

## Overview
**Rajasthan: The Desert Underworld** is an open-world title developed with Unreal Engine 5.4. Engineered with a **Mobile-First High Performance + PC Cinematic Fidelity** dual pipeline, the project brings gritty desert cartel warfare, smuggling routes, royal palace heists, and urban street crime to life.

## Core Features (Phase 1 Foundation)
- **Engine**: Unreal Engine 5.4 (C++ & Blueprint Hybrid Architecture).
- **Target Platforms**: Windows (DirectX 12 SM6, Lumen, Nanite, TSR) and Android (Vulkan / ES 3.1, Mobile Forward Shading, ASTC).
- **Core Systems**:
  - `URajasthanGameInstance`: Non-blocking async save/load and hardware profiling.
  - `ARajasthanGameMode` & `ARajasthanGameState`: 24-hour day/night cycle and dynamic desert weather states (Sandstorms, Heat Haze).
  - `ARajasthanPlayerController`: Enhanced Input mapping contexts (On-Foot, In-Vehicle, Menu) with automatic Android virtual touch controls.
  - `ARajasthanCharacter`: Responsive third-person player with camera boom, sprinting, crouching, stamina depletion/recovery, armor absorption, and seamless vehicle entry/exit.
  - `URajasthanVehicleComponent`: Multi-vehicle architecture (SUVs, desert trucks, auto-rickshaws, motorcycles).
  - `URajasthanTrafficSubsystem`: Dynamic actor pooling and distance-based culling (< 25 vehicles on mobile, < 100 on PC).
  - `URajasthanPoliceSubsystem`: 0 to 5-star wanted system with tactical crime investigation and pursuit heat.
  - `URajasthanMissionSubsystem`: Dynamic quest and contract lifecycle tracker.
  - `URajasthanInventoryComponent`: Grid/slot-based inventory with weight management and stackable items.
  - `URajasthanEconomySubsystem`: 64-bit integer money manager preventing floating-point rounding errors.
  - `URajasthanAudioSubsystem`: Vehicular radio stations (Rajasthani folk, Desi hip-hop, retro classics, police scanner).
  - `URajasthanGameUserSettings`: Dynamic device quality presets (Android Low/Mid/High, PC High/Cinematic).
- **Build Automation**: Ready-to-run GitHub Actions workflow (`.github/workflows/unreal-ci.yml`) for Windows and Android builds.

## Directory Structure
- `Source/`: Production C++ modules and targets (`Rajasthan.Target.cs`, `RajasthanEditor.Target.cs`, `RajasthanCore`).
- `Config/`: Engine, Input, Game, Scalability, DeviceProfiles, and platform configs (`Android/`, `Windows/`).
- `Content/`: Organized asset folders prepared for Phase 2 asset ingestion.
- `docs/`: In-depth architecture, Android optimization, and build manuals.

## Getting Started
See [Setup & Build Guide](file:///storage/emulated/0/GTA/docs/SETUP_AND_BUILD_GUIDE.md) and [Architecture Manual](file:///storage/emulated/0/GTA/docs/ARCHITECTURE.md).
