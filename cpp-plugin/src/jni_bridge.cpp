#include "GameLogic.h"
#include <jni.h>
#include <android/log.h>

#define LOG_TAG "UltimateTTTLogic"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

extern "C" {

// Create a new game and return a pointer (as jlong)
JNIEXPORT jlong JNICALL
Java_com_example_ultimatett_nativebridge_NativeBridge_createGame(JNIEnv* env, jobject thiz) {
    LOGI("Creating game instance");
    UltimateBoard* game = new UltimateBoard();
    return reinterpret_cast<jlong>(game);
}

// Validate move
JNIEXPORT jboolean JNICALL
Java_com_example_ultimatett_nativebridge_NativeBridge_isValidMove(
        JNIEnv* env, jobject thiz, jlong handle, jint boardIdx, jint cellIdx) {

    UltimateBoard* game = reinterpret_cast<UltimateBoard*>(handle);
    return game->isValidMove(boardIdx, cellIdx);
}

// Execute move
JNIEXPORT jboolean JNICALL
Java_com_example_ultimatett_nativebridge_NativeBridge_makeMove(
        JNIEnv* env, jobject thiz, jlong handle, jint boardIdx, jint cellIdx) {

    UltimateBoard* game = reinterpret_cast<UltimateBoard*>(handle);
    return game->makeMove(boardIdx, cellIdx);
}
}
