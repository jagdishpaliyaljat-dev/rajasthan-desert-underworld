# Phase 2: Complete Main Menu & Game UI System Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a complete, production-grade, AAA cinematic mobile and desktop UI/UX system for "RAJASTHAN – THE DESERT UNDERWORLD" in Unreal Engine 5.4 with responsive Android touch support, persistent settings, dynamic HUD/minimap data bindings, and a fully interactive live playable prototype.

**Architecture:** A centralized `URajasthanUIManagerSubsystem` operates as a singleton game instance subsystem governing widget stack management, modal transitions, input routing (`FInputModeGameOnly`, `FInputModeUIOnly`, `FInputModeGameAndUI`), and safe-area adaptations. Individual screen widgets inherit from `URajasthanUserWidget` to provide unified audio feedback, animation hooks, and mobile touch scaling. Real-time gameplay events from `URajasthanEconomySubsystem`, `URajasthanPoliceSubsystem`, and `URajasthanMissionSubsystem` bind directly to UI delegates.

**Architecture Diagram:**

```mermaid
graph TD
    subgraph "Core Subsystems"
        GI[RajasthanGameInstance] --> UIMgr[URajasthanUIManagerSubsystem]
        GI --> Econ[URajasthanEconomySubsystem]
        GI --> Save[URajasthanSaveGame]
        GI --> Settings[URajasthanGameUserSettings]
        World[UWorld] --> Police[URajasthanPoliceSubsystem]
        World --> Missions[URajasthanMissionSubsystem]
    end

    subgraph "UI Management Layer"
        UIMgr --> Stack[Widget Stack & Modal Router]
        UIMgr --> AudioFB[UI Audio & Haptic Feedback]
    end

    subgraph "UI Screens (URajasthanUserWidget)"
        Stack --> W_Main[WBP_MainMenu]
        Stack --> W_Load[WBP_LoadingScreen]
        Stack --> W_HUD[WBP_GameHUD]
        Stack --> W_Minimap[WBP_Minimap]
        Stack --> W_Pause[WBP_PauseMenu]
        Stack --> W_WorldMap[WBP_WorldMap]
        Stack --> W_Settings[WBP_Settings]
        Stack --> W_Garage[WBP_Garage]
        Stack --> W_Phone[WBP_Smartphone]
        Stack --> W_Notify[WBP_Notification]
    end

    subgraph "Data Bindings"
        Econ -.->|Cash Balance Delta| W_HUD
        Police -.->|Wanted Stars & Heat| W_HUD
        Missions -.->|Objective Text| W_HUD
        Settings -.->|Preset & Scalability| W_Settings
        Save -.->|Slots & Metadata| W_Main
    end
```

**Tech Stack:** Unreal Engine 5.4, UMG / Slate, C++20, Enhanced Input, CommonUI, WebGL / HTML5 Touch Engine for Android Termux live verification.

**Spec:** Phase 2: Complete Main Menu & Game UI System Specification.

## Global Constraints

- Engine: Unreal Engine 5.4 compatible C++ and UMG specifications.
- Mobile First: Touch targets minimum 48dp, safe-area and notch support, dual-joystick HUD layout.
- Scalability Tiers: Android Low (30 FPS), Android Mid (45-60 FPS), Android Flagship (60 FPS), PC High, PC Cinematic.
- Strict Economy: 64-bit integer cash balance to prevent IEEE-754 precision drift.
- Zero Fake Features: Every button, toggle, and slider must bind to actual subsystem state or persistent settings.
- Environment: Termux on Android; local compilation must be validated cleanly and accompanied by CI/CD configuration and interactive verification.

## Review Focus

1. **State Preservation:** Does pausing freeze game time without halting UI animations or input processing?
2. **Settings Persistence:** Do changes to graphics, audio, or touch sensitivity survive game reload and apply immediately?
3. **Touch Safe-Area Layout:** Do HUD buttons and minimap avoid physical camera cutouts and curved screen edges?
4. **Input Mode Cleanup:** Does closing modal menus (Pause, Map, Smartphone) cleanly return input control to the player character?
5. **Memory & Leak Safety:** Are widgets properly removed from the viewport and garbage-collected without orphaned delegate handles?

---

## Tasks

### Task 1: Unreal Engine Mobile Configurations & Scalability Profiles
**Files:**
- `Config/DefaultEngine.ini`
- `Config/DefaultGame.ini`
- `Config/DefaultInput.ini`
- `Config/DefaultScalability.ini`
- `Config/DefaultDeviceProfiles.ini`

- [ ] Write `Config/DefaultEngine.ini` configuring Mobile Forward shading, Vulkan SM5/Vulkan Mobile rendering, ASTC texture compression, Slate UI resolution rules, and safe area margins.
- [ ] Write `Config/DefaultGame.ini` defining project identity, viewport client, and primary asset manager rules.
- [ ] Write `Config/DefaultInput.ini` specifying mobile virtual touch joysticks, touch gestures, action mappings for jump, sprint, interact, vehicle enter/exit, and weapon switch.
- [ ] Write `Config/DefaultScalability.ini` defining scalable quality tiers (Low, Medium, High, Ultra) across View Distance, Anti-Aliasing, Shadow Quality, Global Illumination, Reflections, Textures, Effects, and Post Processing.
- [ ] Write `Config/DefaultDeviceProfiles.ini` defining target device tiers for Android (Mali-G78, Adreno 660, Adreno 730/740) and PC fallback.
- [ ] Verify syntax and configuration values match UE5 standards.

### Task 2: Base UI Classes & Audio Feedback System
**Files:**
- `Source/RajasthanCore/UI/RajasthanUserWidget.h`
- `Source/RajasthanCore/UI/RajasthanUserWidget.cpp`
- `Source/RajasthanCore/UI/RajasthanUIManagerSubsystem.h`
- `Source/RajasthanCore/UI/RajasthanUIManagerSubsystem.cpp`
- `Source/RajasthanCore/UI/RajasthanNotificationWidget.h`
- `Source/RajasthanCore/UI/RajasthanNotificationWidget.cpp`

- [ ] Create `URajasthanUserWidget` with native virtual functions for safe-area adjustments, sound playback on hover/click, and focus handling.
- [ ] Expand `URajasthanUIManagerSubsystem` to manage widget registries, active modal stacks, screen transitions, and input mode routing (`SetInputModeGameOnly`, `SetInputModeUIOnly`).
- [ ] Create `URajasthanNotificationWidget` with animated slide-in, queuing, auto-dismiss timers, and severity levels (Info, Warning, Crime/Police, Mission).
- [ ] Build and verify class declarations and exported API macros.

### Task 3: Cinematic Main Menu, Loading Screen & Pause Menu
**Files:**
- `Source/RajasthanCore/UI/RajasthanMainMenuWidget.h`
- `Source/RajasthanCore/UI/RajasthanMainMenuWidget.cpp`
- `Source/RajasthanCore/UI/RajasthanLoadingScreenWidget.h`
- `Source/RajasthanCore/UI/RajasthanLoadingScreenWidget.cpp`
- `Source/RajasthanCore/UI/RajasthanPauseMenuWidget.h`
- `Source/RajasthanCore/UI/RajasthanPauseMenuWidget.cpp`

- [ ] Create `URajasthanMainMenuWidget` handling New Game, Continue, Story Mode, Settings, Garage, Extras, Credits, and Exit Game with audio triggers and animated menu transitions.
- [ ] Create `URajasthanLoadingScreenWidget` with dynamic progress binding, random Rajasthan lore tips, animated spinner, and level transition completion handler.
- [ ] Create `URajasthanPauseMenuWidget` managing Resume, Map, Missions, Character, Inventory, Vehicles, Statistics, Settings, Save Game, and Return to Main Menu with world time dilation pause.
- [ ] Ensure full keyboard, gamepad, and touch event delegation.

### Task 4: In-Game HUD, Minimap & World Map Systems
**Files:**
- `Source/RajasthanCore/UI/RajasthanHUDWidget.h`
- `Source/RajasthanCore/UI/RajasthanHUDWidget.cpp`
- `Source/RajasthanCore/UI/RajasthanMinimapWidget.h`
- `Source/RajasthanCore/UI/RajasthanMinimapWidget.cpp`
- `Source/RajasthanCore/UI/RajasthanWorldMapWidget.h`
- `Source/RajasthanCore/UI/RajasthanWorldMapWidget.cpp`

- [ ] Create `URajasthanHUDWidget` displaying Health, Armor, Stamina, Weapon, Ammo, Cash (Rupees ₹), Wanted Stars (1-5), Mission Objective, Clock, Location Name, and Vehicle Dashboard (Speed, Fuel, Damage).
- [ ] Create `URajasthanMinimapWidget` with player compass, rotation modes, zoom levels, GPS waypoint track, and dynamic blip rendering for police, missions, shops, hospitals, and garages.
- [ ] Create `URajasthanWorldMapWidget` featuring Rajasthan regions (Jaipur, Jodhpur, Udaipur, Jaisalmer, Bikaner, Kota, Ajmer, Pushkar, Mount Abu), pan/zoom controls, fast travel, and waypoint placement.
- [ ] Wire delegates to `URajasthanEconomySubsystem`, `URajasthanPoliceSubsystem`, and `URajasthanMissionSubsystem`.

### Task 5: Settings, Garage & In-Game Smartphone Subsystems
**Files:**
- `Source/RajasthanCore/UI/RajasthanSettingsWidget.h`
- `Source/RajasthanCore/UI/RajasthanSettingsWidget.cpp`
- `Source/RajasthanCore/UI/RajasthanGarageWidget.h`
- `Source/RajasthanCore/UI/RajasthanGarageWidget.cpp`
- `Source/RajasthanCore/UI/RajasthanSmartphoneWidget.h`
- `Source/RajasthanCore/UI/RajasthanSmartphoneWidget.cpp`

- [ ] Create `URajasthanSettingsWidget` covering Graphics presets (Low to Ultra), Audio sliders (Master, Music, SFX, Voice), Controls (Touch sensitivity, Invert, Layout), and Gameplay toggles with persistent `URajasthanGameUserSettings` saving.
- [ ] Create `URajasthanGarageWidget` rendering vehicle model specs (Speed, Acceleration, Handling, Armor/Condition), customization tabs (Paint, Armor, Turbo), and vehicle spawn selection.
- [ ] Create `URajasthanSmartphoneWidget` implementing protagonist smartphone OS ("Marwar OS") with apps: Dialer/Contacts, Messages, Banking/Hawala Transfer, GPS Map, Camera, Cartel Contracts, and System Settings.
- [ ] Verify clean integration with GameInstance and PlayerController.

### Task 6: Interactive Mobile UI Live App (AntiGem Live App & Touch WebGL Engine)
**Files:**
- `Content/UI/App/index.html`
- `Content/UI/App/ui_engine.js`
- `Content/UI/App/ui_styles.css`
- `Content/UI/App/audio_synth.js`

- [ ] Create complete responsive WebGL/HTML5 touch interface running directly in AntiGem's ````html_app```` block.
- [ ] Implement all 10 screens: Main Menu, Loading Screen with tips, HUD with live gauges & touch joysticks, Minimap with GPS, World Map with region zoom, Pause Menu, Settings with LocalStorage persistence, Garage with 3D vehicle inspection, and Smartphone with functional apps.
- [ ] Implement procedural Web Audio API sound synthesizer for UI clicks, wanted sirens, mission chimes, and desert wind ambiance.
- [ ] Support portrait/landscape orientation, notch safe-area padding, and dual touch joystick emulation.

### Task 7: Automated Verification, CI/CD Pipeline & Documentation
**Files:**
- `.github/workflows/android-build.yml`
- `Tests/Test_RajasthanUI.py`
- `docs/Phase2_UI_System_Architecture.md`

- [ ] Write Python test suite `Tests/Test_RajasthanUI.py` to validate:
  - Settings serialization and persistence
  - Cash balance integer precision without float drift
  - Wanted level 1-5 transitions and heat calculation
  - UI mode state machine transitions and input routing
  - All file assets and config existence
- [ ] Write GitHub Actions Android CI/CD workflow `.github/workflows/android-build.yml` for automated UE5 packaging, APK signing, and artifact generation.
- [ ] Run test suite and document complete architectural deliverables and testing report.
