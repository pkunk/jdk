/*
* SDL-based implementation of libjsound for Linux (MIDI).
 */

#include <jni.h>
#include "PLATFORM_API_LinuxOS_SDL_CommonUtils.h"

JNIEXPORT jboolean JNICALL Java_com_sun_media_sound_Platform_nIsBigEndian(JNIEnv *env, jclass cls) {
    unsigned short x = 1;
    return (*(unsigned char *)&x == 0) ? JNI_TRUE : JNI_FALSE;
}
