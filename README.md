# Florida-Mobile

Android-first native C++ game project targeting an APK. The intended world is the complete GTA San Andreas map, loaded from game data selected locally on the Android device.

## Current implementation status

- Android Gradle application scaffold with Kotlin lifecycle wrapper and JNI.
- OpenGL ES 3 surface and native C++20 library.
- Android Storage Access Framework folder picker. It imports the selected game's `data/` and `models/` directories into app-scoped storage, then runs the native asset indexer.
- MIT-licensed openSA parsers integrated for IMG v2, GTA DAT/IDE/text IPL, binary IPL and COL collision records, plus a streaming archive directory.
- Pinned MIT-licensed librw dependency and a CPU-side DFF clump/triangle decoder for CPU-readable geometry; GPU upload/draw and complete native DFF coverage are not yet implemented.
- RenderWare chunk inspection utilities and a small DFF decode diagnostic are included; TXD texture decoding is still pending.
- Editable world-object registry supports add, remove, enable/disable, move and spatial visibility queries.
- **No NPCs, pedestrians, traffic or vehicles are spawned or implemented as gameplay systems**, per current project scope.

The current app is an import/engine foundation. It does not yet render GTA DFF geometry or TXD textures, does not yet convert all IPL placements into live renderable entities, and is not yet a playable San Andreas build. No successful APK build has been confirmed yet; the GitHub Actions workflow must complete successfully before an APK artifact can be provided.

## Android import

1. Open the app.
2. Tap **IMPORT GTA SA DATA**.
3. Select the GTA San Andreas root folder containing both `data/` and `models/`.
4. Keep the app open while it copies the directories and indexes the archives.

The import can require substantial free storage because model archives are large. The copy is placed in app-specific external storage when available, with internal app storage as fallback. Android may report a storage error if there is not enough free space.

## Build requirements

- JDK 17
- Android SDK platform 35 and build tools 35.0.0
- Android NDK 27.2.12479018
- CMake 3.22.1
- Gradle 8.9 / Android Gradle Plugin 8.7.3

GitHub Actions is configured to build a debug APK and upload it as `Florida-Mobile-debug-apk`.

## Next implementation stages

1. Convert every text and binary IPL placement into a streamed renderable world object.
2. Complete DFF decoding for all San Andreas native geometry formats and upload mesh data to OpenGL ES.
3. TXD texture decoding/upload and material binding.
4. COL collision integration, player controller and camera.
5. Terrain/water/sky, lighting, touch HUD and Android performance profiling.

NPC and vehicle systems remain intentionally out of scope until requested.

## Asset and licensing policy

This repository does not include Rockstar game archives or extracted proprietary game data. Supply only game files you are entitled to use. Do not publish original game archives or extracted copyrighted resources in this public repository without redistribution permission.

## Layout

- `app/src/main/java`: Android activity, folder import and OpenGL ES surface.
- `app/src/main/cpp/engine`: native world/index systems.
- `app/src/main/cpp/vendor/opensA`: attributed openSA parsers.
