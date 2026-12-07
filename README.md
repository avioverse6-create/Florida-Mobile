# Florida-Mobile

Android-first native game project. Target: Android APK, C++20 engine core, Android NDK/CMake and OpenGL ES 3.

## Current status

This is the initial Android application scaffold. It is not yet a playable game and does not yet contain or render the San Andreas world.

## Build requirements

- JDK 17
- Android SDK 35
- Android NDK (side-by-side)
- CMake 3.22.1
- Gradle 8.x / Android Gradle Plugin 8.7.3

Open the repository as an Android Gradle project and build the app module. A Gradle wrapper will be added after validating the Android build environment.

## Roadmap

1. Validate native Android build for arm64-v8a.
2. Add a licensed asset import pipeline and asset provenance manifest.
3. Implement IDE/IPL world metadata parsing and DFF/TXD/COL resource readers with test fixtures.
4. Implement spatial streaming, LOD, collision and mobile memory budgets.
5. Add player controller, camera, vehicles, NPC systems and editable HUD.

## Assets and licensing

No proprietary GTA San Andreas game data is included. Do not commit original game archives or extracted copyrighted assets to this public repository without redistribution permission. User-provided assets must have documented provenance and suitable rights for the intended distribution.

## Layout

- app/src/main/java: Android activity and OpenGL ES surface
- app/src/main/cpp: C++ native entry points
- app/src/main/cpp/engine: platform-independent engine systems
