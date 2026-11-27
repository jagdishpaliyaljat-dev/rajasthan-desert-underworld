# Setup & Build Guide
## Rajasthan: The Desert Underworld — Phase 1

### 1. Prerequisites
- **Unreal Engine 5.4.x** (Official Epic Games release or source build).
- **Windows**: Visual Studio 2022 (v17.6+) with:
  - Desktop development with C++
  - .NET Core 3.1 & .NET 6.0/8.0 Runtimes
  - Windows 10/11 SDK (10.0.19041+)
  - Game development with C++ (Unreal Engine Installer components)
- **Android Support**:
  - Android Studio Hedgehog (2023.1.1+) or Flamingo
  - Android SDK Command-line Tools (Latest)
  - Android SDK Platform 34 (API 34)
  - Android NDK `r25b` (25.1.8937393) or `r26b`
  - Java Development Kit (JDK 17)

---

### 2. Opening the Project in Unreal Engine 5.4

#### Option A: Direct Open via File Explorer
1. Navigate to the project root directory: `Rajasthan/`
2. Right-click `Rajasthan.uproject` -> select **Generate Visual Studio project files**.
3. Double-click `Rajasthan.sln` to open in Visual Studio 2022 (or Rider).
4. Select `Development Editor` configuration and `Win64` platform.
5. Press `F5` (or click Build & Run) to compile the C++ classes and launch the Unreal Editor.

#### Option B: Terminal Command (UnrealBuildTool)
```cmd
REM Generate Project Files
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\Build.bat" -projectfiles -project="%CD%\Rajasthan.uproject" -game -engine -progress

REM Compile Editor Target
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\Build.bat" RajasthanEditor Win64 Development "%CD%\Rajasthan.uproject" -waitmutex
```

---

### 3. Packaging Windows Development Build
From the terminal or CI/CD script:
```cmd
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun ^
  -project="%CD%\Rajasthan.uproject" ^
  -noP4 ^
  -platform=Win64 ^
  -clientconfig=Development ^
  -serverconfig=Development ^
  -build ^
  -cook ^
  -stage ^
  -pak ^
  -archive ^
  -archivedirectory="%CD%\Saved\Builds\Windows"
```

---

### 4. Packaging Android APK (ASTC / Vulkan)
1. Verify Android environment variables:
   ```cmd
   set ANDROID_HOME=C:\Users\%USERNAME%\AppData\Local\Android\Sdk
   set NDKROOT=%ANDROID_HOME%\ndk\25.1.8937393
   set JAVA_HOME=C:\Program Files\Android\Android Studio\jbr
   ```
2. Run packaging command:
   ```cmd
   "C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun ^
     -project="%CD%\Rajasthan.uproject" ^
     -noP4 ^
     -platform=Android ^
     -cookflavor=ASTC ^
     -clientconfig=Development ^
     -build ^
     -cook ^
     -package ^
     -stage ^
     -pak ^
     -archive ^
     -archivedirectory="%CD%\Saved\Builds\Android"
   ```
3. Install generated APK onto test Android device via ADB:
   ```cmd
   adb install Saved\Builds\Android\Rajasthan-Android-Development.apk
   ```

---

### 5. Verified File Structure Overview
```
Rajasthan/
├── .github/
│   └── workflows/
│       └── unreal-ci.yml
├── Config/
│   ├── Android/
│   │   └── AndroidEngine.ini
│   ├── Windows/
│   │   └── WindowsEngine.ini
│   ├── DefaultDeviceProfiles.ini
│   ├── DefaultEngine.ini
│   ├── DefaultGame.ini
│   ├── DefaultInput.ini
│   └── DefaultScalability.ini
├── Content/
│   ├── AI/
│   ├── Animations/
│   ├── Audio/
│   ├── Buildings/
│   ├── Characters/
│   ├── Cinematics/
│   ├── Core/
│   ├── Environment/
│   ├── Maps/
│   ├── Materials/
│   ├── Missions/
│   ├── NPC/
│   ├── Police/
│   ├── Textures/
│   ├── Traffic/
│   ├── UI/
│   ├── Vehicles/
│   ├── VFX/
│   ├── Weapons/
│   └── World/
├── docs/
│   ├── ANDROID_OPTIMIZATION_GUIDE.md
│   ├── ARCHITECTURE.md
│   └── SETUP_AND_BUILD_GUIDE.md
├── Source/
│   ├── Rajasthan.Target.cs
│   ├── RajasthanEditor.Target.cs
│   └── RajasthanCore/
│       ├── AI/
│       │   ├── RajasthanNPCCharacter.h
│       │   └── RajasthanNPCCharacter.cpp
│       ├── Audio/
│       │   ├── RajasthanAudioSubsystem.h
│       │   └── RajasthanAudioSubsystem.cpp
│       ├── Data/
│       │   ├── RajasthanGameplayTags.h
│       │   ├── RajasthanGameplayTags.cpp
│       │   ├── RajasthanItemDataAsset.h
│       │   └── RajasthanItemDataAsset.cpp
│       ├── Economy/
│       │   ├── RajasthanEconomySubsystem.h
│       │   └── RajasthanEconomySubsystem.cpp
│       ├── Game/
│       │   ├── RajasthanGameInstance.h
│       │   ├── RajasthanGameInstance.cpp
│       │   ├── RajasthanGameMode.h
│       │   ├── RajasthanGameMode.cpp
│       │   ├── RajasthanGameState.h
│       │   └── RajasthanGameState.cpp
│       ├── Inventory/
│       │   ├── RajasthanInventoryComponent.h
│       │   └── RajasthanInventoryComponent.cpp
│       ├── Missions/
│       │   ├── RajasthanMissionSubsystem.h
│       │   └── RajasthanMissionSubsystem.cpp
│       ├── Player/
│       │   ├── RajasthanCharacter.h
│       │   ├── RajasthanCharacter.cpp
│       │   ├── RajasthanPlayerController.h
│       │   └── RajasthanPlayerController.cpp
│       ├── Police/
│       │   ├── RajasthanPoliceSubsystem.h
│       │   └── RajasthanPoliceSubsystem.cpp
│       ├── Save/
│       │   ├── RajasthanSaveGame.h
│       │   └── RajasthanSaveGame.cpp
│       ├── Settings/
│       │   ├── RajasthanGameUserSettings.h
│       │   └── RajasthanGameUserSettings.cpp
│       ├── Traffic/
│       │   ├── RajasthanTrafficSubsystem.h
│       │   └── RajasthanTrafficSubsystem.cpp
│       ├── UI/
│       │   ├── RajasthanHUD.h
│       │   ├── RajasthanHUD.cpp
│       │   ├── RajasthanUIManagerSubsystem.h
│       │   └── RajasthanUIManagerSubsystem.cpp
│       ├── Vehicles/
│       │   ├── RajasthanVehicleComponent.h
│       │   └── RajasthanVehicleComponent.cpp
│       ├── RajasthanCore.Build.cs
│       ├── RajasthanCoreModule.h
│       └── RajasthanCoreModule.cpp
├── .gitignore
├── Rajasthan.uproject
└── README.md
```
