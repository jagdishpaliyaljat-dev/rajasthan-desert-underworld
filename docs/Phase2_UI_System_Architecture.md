# Rajasthan: The Desert Underworld - Phase 2 UI System Architecture

## Overview
Phase 2 establishes the complete production-grade AAA Mobile and Desktop UI/UX interface architecture for **Rajasthan: The Desert Underworld**, built for Unreal Engine 5.4 with native Android optimization, responsive touch scaling, and persistent settings.

---

## 1. Unreal Engine 5.4 C++ Architecture

### Central UI Subsystem: `URajasthanUIManagerSubsystem`
Inherits from `UGameInstanceSubsystem`. Serves as the central router for:
- Screen state transitions (`SetUIMode(ERajasthanUIMode NewMode)`)
- Modal stack management (`PushModalWidget`, `PopModalWidget`, `ClearAllModals`)
- Input routing (`FInputModeGameOnly`, `FInputModeUIOnly`, `FInputModeGameAndUI`)
- Dynamic global notification dispatch (`ShowNotification`)

### Base Screen Class: `URajasthanUserWidget`
Inherits from `UUserWidget`. Provides:
- Mobile safe area and camera notch calculation (`CalculateSafeAreaPadding()`)
- Sound effect hooks (`PlayUISound(ERajasthanUISoundType SoundType)`)
- Android haptic feedback invocation (`TriggerHapticFeedback(int32 Intensity)`)

### Implemented Screen Widgets
1. **`URajasthanMainMenuWidget`**: Cinematic main menu handling New Game, Continue, Story Mode, Settings, Garage, Extras, Credits, and Exit Game.
2. **`URajasthanLoadingScreenWidget`**: Level streaming progress bar (0-100%), background scenes, and Rajasthani underworld lore tips.
3. **`URajasthanHUDWidget`**: Complete open-world HUD displaying Health, Armor, Stamina, Weapon, Ammo, Cash in Rupees (₹), Wanted Stars (1-5), Mission Objective, Time of Day, Location, and Vehicle Dashboard (Speedometer, Fuel, Damage).
4. **`URajasthanMinimapWidget`**: Real-time rotating radar tracking player compass angle, roads, and blips for police, missions, shops, garages, hospitals, and landmarks.
5. **`URajasthanWorldMapWidget`**: Large interactive Rajasthan map covering Jaipur, Jodhpur, Udaipur, Jaisalmer, Bikaner, Kota, Ajmer, Pushkar, and Mount Abu.
6. **`URajasthanPauseMenuWidget`**: Complete game pause menu with Resume, Map, Missions, Character, Inventory, Vehicles, Statistics, Settings, and Save Game.
7. **`URajasthanSettingsWidget`**: Graphics presets (Low, Medium, High, Ultra), FPS limiter, VSync, 4-channel audio sliders, and touch sensitivity.
8. **`URajasthanGarageWidget`**: Vehicle showcase (Thar 4x4, Bullet 350, Scorpio, Hayabusa), real-time specs, armor/turbo tuning, and vehicle delivery.
9. **`URajasthanSmartphoneWidget`**: Protagonist's "Marwar OS" with Contacts, Calls, Signal Messages, Hawala Banking transfers, and GPS.
10. **`URajasthanNotificationWidget`**: Dynamic animated notification banner for alerts, mission objectives, and police wanted warnings.

---

## 2. Unreal Engine Configuration & Scalability

- **`Config/DefaultEngine.ini`**: Configures Mobile Forward Shading, Vulkan SM5/Mobile HDR, ASTC texture compression, and Slate UI shortest-side scaling.
- **`Config/DefaultScalability.ini`**: Defines quality tiers across View Distance, Shadow cascades, Textures, Particles, and Post-Processing.
- **`Config/DefaultDeviceProfiles.ini`**: Tailors target hardware profiles for `Android_Low` (30 FPS), `Android_Mid` (45 FPS), and `Android_High` (60 FPS).
- **`Config/DefaultInput.ini`**: Configures touch joysticks, touch gestures, and gamepad/keyboard action bindings.

---

## 3. Interactive Mobile Live Companion

Located at `Content/UI/App/index.html`. Fully playable on touchscreen Android devices directly within AntiGem:
- Live particle canvas simulating Thar Desert dunes, starry nights, and sand storms.
- Circular minimap radar with animated blips and player compass.
- Interactive Rajasthan world map with GPS waypoint tagging.
- 3D rotating vehicle turntable in the Garage with live spec bars.
- Functional Hawala banking on the in-game smartphone updating cash directly in the HUD.
- Procedural Web Audio API sound synthesizer producing clicks, wanted sirens, and chimes without external file dependencies.

---

## 4. Verification & Testing

- Automated test suite `Tests/Test_RajasthanUI.py` validates all configurations, C++ headers, integer cash precision, and screen coverage.
- CI/CD workflow `.github/workflows/android-build.yml` enables automated remote compilation, packaging, and APK signing.
