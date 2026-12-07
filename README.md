# Florida-Mobile

Android-first native C++ game project targeting an APK. The intended world is the complete GTA San Andreas map, loaded from game data supplied locally by the user.

## Current implementation status

- Android Gradle application scaffold with Kotlin lifecycle wrapper and JNI.
- C++20 native library and OpenGL ES 3 surface.
- MIT-licensed openSA parsers integrated for IMG v2, GTA DAT/IDE/text IPL, binary IPL, RenderWare chunk validation and COL collision records.
- Game-data indexer scans core archives and reports parsed resource counts.
- Editable world-object registry supports add, remove, enable/disable, move and spatial visibility queries.
- **No NPCs, pedestrians, traffic or vehicles are implemented or spawned**, per current project scope.

This is still an engine foundation. It does not yet render GTA DFF geometry or TXD textures, does not yet decode every binary IPL sector into renderable entities, and is not yet a playable San Andreas build. No APK has been confirmed successful yet; check the Android Actions workflow for build status.

## Build requirements

- JDK 17
- Android SDK 35
- Android NDK side-by-side
- CMake 3.22.1
- Gradle 8.9 / Android Gradle Plugin 8.7.3

Build with `gradle :app:assembleDebug` in an Android build environment.

## Next implementation stages

1. Android Storage Access Framework integration for selecting local game data without a PC.
2. Complete streaming-world manifest construction from DAT, IDE, IPL and IMG archives.
3. RenderWare DFF geometry decoding, TXD texture decoding/upload and COL collision integration.
4. Camera, player controller, terrain/water/sky, lighting and touch HUD.
5. Mobile memory budgets, LOD, async IO and device profiling.

NPC and vehicle systems remain intentionally out of scope until requested.

## Asset and licensing policy

This repository does not include Rockstar game archives or extracted proprietary game data. Supply only game files you are entitled to use. Do not publish original game archives or extracted copyrighted resources in this public repository without redistribution permission.

## Layout

- `app/src/main/java`: Android activity and OpenGL ES surface.
- `app/src/main/cpp/engine`: native world/index systems.
- `app/src/main/cpp/vendor/opensA`: attributed openSA parsers.
