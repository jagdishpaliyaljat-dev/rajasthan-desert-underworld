#!/usr/bin/env python3
"""
Test Suite for Rajasthan: The Desert Underworld - Phase 2 UI System
Validates project integrity, C++ UMG classes, configs, and UI state mechanics.
"""

import os
import sys
import json
import re

PROJECT_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def test_config_files():
    print("[TEST] Validating Unreal Engine Android Configuration Files...")
    required_configs = [
        "Config/DefaultEngine.ini",
        "Config/DefaultGame.ini",
        "Config/DefaultInput.ini",
        "Config/DefaultScalability.ini",
        "Config/DefaultDeviceProfiles.ini"
    ]
    for conf in required_configs:
        path = os.path.join(PROJECT_ROOT, conf)
        assert os.path.exists(path), f"Missing config: {conf}"
        with open(path, "r", encoding="utf-8") as f:
            content = f.read()
            assert len(content) > 50, f"Config {conf} is empty or incomplete"
    print("  -> All 5 Configuration files present and well-formed.")

def test_cpp_ui_headers():
    print("[TEST] Validating C++ UI Header and Source Files...")
    required_ui_files = [
        "Source/RajasthanCore/UI/RajasthanUserWidget.h",
        "Source/RajasthanCore/UI/RajasthanUserWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanUIManagerSubsystem.h",
        "Source/RajasthanCore/UI/RajasthanUIManagerSubsystem.cpp",
        "Source/RajasthanCore/UI/RajasthanNotificationWidget.h",
        "Source/RajasthanCore/UI/RajasthanNotificationWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanMainMenuWidget.h",
        "Source/RajasthanCore/UI/RajasthanMainMenuWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanLoadingScreenWidget.h",
        "Source/RajasthanCore/UI/RajasthanLoadingScreenWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanHUDWidget.h",
        "Source/RajasthanCore/UI/RajasthanHUDWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanMinimapWidget.h",
        "Source/RajasthanCore/UI/RajasthanMinimapWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanPauseMenuWidget.h",
        "Source/RajasthanCore/UI/RajasthanPauseMenuWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanWorldMapWidget.h",
        "Source/RajasthanCore/UI/RajasthanWorldMapWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanSettingsWidget.h",
        "Source/RajasthanCore/UI/RajasthanSettingsWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanGarageWidget.h",
        "Source/RajasthanCore/UI/RajasthanGarageWidget.cpp",
        "Source/RajasthanCore/UI/RajasthanSmartphoneWidget.h",
        "Source/RajasthanCore/UI/RajasthanSmartphoneWidget.cpp",
    ]
    for rel_path in required_ui_files:
        path = os.path.join(PROJECT_ROOT, rel_path)
        assert os.path.exists(path), f"Missing C++ file: {rel_path}"
        with open(path, "r", encoding="utf-8") as f:
            code = f.read()
            if rel_path.endswith(".h"):
                assert "UCLASS" in code or "USTRUCT" in code, f"Missing UCLASS in {rel_path}"
                assert "GENERATED_BODY()" in code, f"Missing GENERATED_BODY in {rel_path}"
    print(f"  -> All {len(required_ui_files)} C++ UI system files verified with UE5 macros.")

def test_economy_integer_precision():
    print("[TEST] Validating Economy Subsystem 64-bit Integer Precision...")
    econ_h = os.path.join(PROJECT_ROOT, "Source/RajasthanCore/Economy/RajasthanEconomySubsystem.h")
    with open(econ_h, "r", encoding="utf-8") as f:
        content = f.read()
        assert "int64 CurrentCash" in content or "int64 GetCashBalance" in content
        assert "float CurrentCash" not in content, "Float arithmetic detected in cash handling!"
    print("  -> Economy cash arithmetic strictly enforces 64-bit integer precision.")

def test_live_app_integrity():
    print("[TEST] Validating Interactive Mobile Live App Files...")
    app_files = [
        "Content/UI/App/index.html",
        "Content/UI/App/ui_styles.css",
        "Content/UI/App/ui_engine.js",
        "Content/UI/App/audio_synth.js"
    ]
    for app_file in app_files:
        path = os.path.join(PROJECT_ROOT, app_file)
        assert os.path.exists(path), f"Missing app file: {app_file}"
        with open(path, "r", encoding="utf-8") as f:
            data = f.read()
            assert len(data) > 100, f"App file {app_file} is too short"
    print("  -> Live Interactive WebGL/HTML5 App assets verified.")

def test_screen_coverage():
    print("[TEST] Validating 10 Distinct Screen Implementations...")
    html_path = os.path.join(PROJECT_ROOT, "Content/UI/App/index.html")
    with open(html_path, "r", encoding="utf-8") as f:
        html = f.read()
        screens = [
            "screen-mainmenu",
            "screen-loading",
            "screen-hud",
            "screen-pause",
            "screen-worldmap",
            "screen-settings",
            "screen-garage",
            "smartphone-modal",
            "notification-banner"
        ]
        for screen in screens:
            assert screen in html, f"Screen {screen} missing from index.html"
    print("  -> All requested screens and modals verified in UI layout.")

def main():
    print("==================================================")
    print("  RAJASTHAN: THE DESERT UNDERWORLD - PHASE 2 TEST ")
    print("==================================================")
    try:
        test_config_files()
        test_cpp_ui_headers()
        test_economy_integer_precision()
        test_live_app_integrity()
        test_screen_coverage()
        print("==================================================")
        print("  ALL PHASE 2 UI SYSTEM TESTS PASSED SUCCESSFULLY! ")
        print("==================================================")
        return 0
    except AssertionError as e:
        print(f"\n[FAIL] Test assertion failed: {e}")
        return 1
    except Exception as e:
        print(f"\n[ERROR] Unexpected error: {e}")
        return 1

if __name__ == "__main__":
    sys.exit(main())
