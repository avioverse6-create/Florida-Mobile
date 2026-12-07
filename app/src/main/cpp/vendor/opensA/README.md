# openSA parser attribution

The IMG v2, text data, binary IPL, RenderWare chunk inspection and collision parsing files in this directory are sourced from the MIT-licensed openSA project: https://github.com/LakoMoor/openSA (sa_port/src). See the upstream LICENSE in that repository. Android-specific portability changes are documented in UPSTREAM.md.

These parsers inspect/parse resource structures; they are not by themselves a complete RenderWare model or texture renderer.


The Android build also fetches the MIT-licensed `aap/librw` source at pinned commit `18532c2e13efbc1aa43f0b00b4459831f9414de0` using CMake FetchContent. Its license is recorded in `../librw/LICENSE`. The current integration initializes its headless reader and exposes CPU-side DFF mesh extraction; OpenGL ES upload, TXD decoding and world placement rendering are still separate implementation stages.
