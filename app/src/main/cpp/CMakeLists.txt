cmake_minimum_required(VERSION 3.22.1)
project(florida_native LANGUAGES CXX)

include(FetchContent)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(LIBRW_PLATFORM NULL CACHE STRING "" FORCE)
set(LIBRW_TOOLS OFF CACHE BOOL "" FORCE)
set(LIBRW_INSTALL OFF CACHE BOOL "" FORCE)
set(LIBRW_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(librw
    GIT_REPOSITORY https://github.com/aap/librw.git
    GIT_TAG 18532c2e13efbc1aa43f0b00b4459831f9414de0
)
FetchContent_MakeAvailable(librw)

add_library(florida_native SHARED
    native-lib.cpp
    engine/WorldStream.cpp
    engine/GameAssetIndex.cpp
    engine/RenderWareModel.cpp
    vendor/opensA/ImgV2.cpp
    vendor/opensA/TextData.cpp
    vendor/opensA/BinaryIpl.cpp
    vendor/opensA/RwChunks.cpp
    vendor/opensA/ColBounds.cpp
    vendor/opensA/StreamingWorld.cpp
    vendor/opensA/Streamer.cpp
)
target_compile_features(florida_native PRIVATE cxx_std_20)
target_compile_options(florida_native PRIVATE -Wall -Wextra -Wpedantic)
find_library(log-lib log)
find_library(gles-lib GLESv3)
target_link_libraries(florida_native PRIVATE librw::librw ${log-lib} ${gles-lib})
