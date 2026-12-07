#include <jni.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include <string>
#include "engine/WorldStream.h"
#include "engine/GameAssetIndex.h"
#include "engine/RenderWareModel.h"

namespace {
    WorldStream g_world;
    bool g_initialized = false;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_floridamobile_game_MainActivity_nativeCreate(JNIEnv*, jobject) {
    g_initialized = true;
    glEnable(GL_DEPTH_TEST);
    std::string rwError;
    if (!InitializeRenderWare(&rwError)) {
        __android_log_print(ANDROID_LOG_ERROR, "FloridaMobile", "RenderWare init failed: %s", rwError.c_str());
    } else {
        __android_log_print(ANDROID_LOG_INFO, "FloridaMobile", "RenderWare decoder initialized");
    }
    __android_log_print(ANDROID_LOG_INFO, "FloridaMobile", "Native core initialized");
    return JNI_TRUE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_floridamobile_game_MainActivity_nativeResize(JNIEnv*, jobject, jint w, jint h) {
    glViewport(0, 0, w, h);
}

extern "C" JNIEXPORT void JNICALL
Java_com_floridamobile_game_MainActivity_nativeRender(JNIEnv*, jobject) {
    if (!g_initialized) return;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_floridamobile_game_MainActivity_nativeScanGameData(JNIEnv* env, jobject, jstring path) {
    if (path == nullptr) return env->NewStringUTF("No game-data directory selected.");
    const char* chars = env->GetStringUTFChars(path, nullptr);
    if (chars == nullptr) return env->NewStringUTF("Unable to read selected directory path.");
    const GameAssetIndex index = IndexGameDataDirectory(chars);
    env->ReleaseStringUTFChars(path, chars);

    std::string report;
    if (!index.valid) {
        report = "Game data scan failed: " + index.error;
    } else {
        report = "GTA SA data indexed.\n";
        report += "IDE files: " + std::to_string(index.ideFiles) + "\n";
        report += "IPL files: " + std::to_string(index.iplFiles) + "\n";
        report += "Text placements: " + std::to_string(index.textInstances) + "\n";
        report += "Binary IPL placements: " + std::to_string(index.binaryInstances) + "\n";
        report += "IMG archives: " + std::to_string(index.imgArchives) + "\n";
        report += "IMG entries: " + std::to_string(index.imgEntries) + "\n";
        report += "Collision models: " + std::to_string(index.collisionModels) + "\n";
        report += "DFF/TXD resources indexed: " + std::to_string(index.renderWareFiles) + "\n";
        report += "DFF models decoded: " + std::to_string(index.decodedDffModels) + "\n";
        report += "Decoded vertices: " + std::to_string(index.decodedDffVertices) + "\n";
        report += "Decoded triangles: " + std::to_string(index.decodedDffTriangles) + "\n";
        report += "Streaming archives: " + std::to_string(index.streamingArchives) + "\n";
        report += "Indexed streaming resources: " + std::to_string(index.streamingResources) + "\n";
        if (!index.streamingError.empty()) report += "Streaming note: " + index.streamingError + "\n";
        report += "NPCs and vehicles are not spawned.";
        __android_log_print(ANDROID_LOG_INFO, "FloridaMobile", "%s", report.c_str());
    }
    return env->NewStringUTF(report.c_str());
}

extern "C" JNIEXPORT void JNICALL
Java_com_floridamobile_game_MainActivity_nativeDestroy(JNIEnv*, jobject) {
    g_world.clear();
    g_initialized = false;
}
