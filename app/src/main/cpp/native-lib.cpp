#include <jni.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include "engine/WorldStream.h"
namespace { WorldStream g_world; bool g_initialized=false; }
extern "C" JNIEXPORT jboolean JNICALL Java_com_floridamobile_game_MainActivity_nativeCreate(JNIEnv*,jobject){g_initialized=true;__android_log_print(ANDROID_LOG_INFO,"FloridaMobile","Native core initialized");return JNI_TRUE;}
extern "C" JNIEXPORT void JNICALL Java_com_floridamobile_game_MainActivity_nativeResize(JNIEnv*,jobject,jint w,jint h){glViewport(0,0,w,h);}
extern "C" JNIEXPORT void JNICALL Java_com_floridamobile_game_MainActivity_nativeRender(JNIEnv*,jobject){if(!g_initialized)return;}
extern "C" JNIEXPORT void JNICALL Java_com_floridamobile_game_MainActivity_nativeDestroy(JNIEnv*,jobject){g_world.clear();g_initialized=false;}
