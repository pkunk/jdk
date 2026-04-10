/*
 * SDL-based implementation of libjsound for Linux.
 */

#include <SDL2/SDL.h>
#include <string.h>
#include <stdlib.h>
#include "PLATFORM_API_LinuxOS_SDL_CommonUtils.h"
#include "DirectAudio.h"

#if USE_DAUDIO == TRUE

// Structure to hold SDL audio device information
typedef struct tag_SDL_AudioInfo {
    SDL_AudioDeviceID deviceID;
    SDL_AudioSpec spec;
    int isSource;
    int bufferSize;
    int frameSize;
    SDL_AudioCVT cvt;
    int needs_cvt;
    void* buffer;
    int buffer_pos;
    int buffer_len;
    Uint64 byte_position;
    SDL_bool running;
} SDL_AudioInfo;

// For now, we only support the default device
INT32 DAUDIO_GetDirectAudioDeviceCount() {
    // SDL_Init(SDL_INIT_AUDIO) should be called. 
    // We'll do it lazily or in a static initializer if possible.
    if (SDL_WasInit(SDL_INIT_AUDIO) == 0) {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) {
            return 0;
        }
    }
    // +1 for default device
    return SDL_GetNumAudioDevices(0) + 1;
}

INT32 DAUDIO_GetDirectAudioDeviceDescription(INT32 mixerIndex, DirectAudioDeviceDescription* description) {
    if (SDL_WasInit(SDL_INIT_AUDIO) == 0) {
        SDL_InitSubSystem(SDL_INIT_AUDIO);
    }

    description->maxSimulLines = -1; // unlimited
    description->deviceID = mixerIndex;
    
    if (mixerIndex == 0) {
        strncpy(description->name, "SDL Default Device", DAUDIO_STRING_LENGTH);
    } else {
        const char* name = SDL_GetAudioDeviceName(mixerIndex - 1, 0);
        if (name) {
            strncpy(description->name, name, DAUDIO_STRING_LENGTH);
        } else {
            strncpy(description->name, "Unknown SDL Device", DAUDIO_STRING_LENGTH);
        }
    }
    strncpy(description->vendor, "SDL Community", DAUDIO_STRING_LENGTH);
    strncpy(description->description, "SDL Audio Device", DAUDIO_STRING_LENGTH);
    strncpy(description->version, "2.0", DAUDIO_STRING_LENGTH);

    return TRUE;
}

void DAUDIO_GetFormats(INT32 mixerIndex, INT32 deviceID, int isSource, void* creator) {
    // SDL2 supports many formats. We'll list common ones.
    // significantBits, frameSizeInBytes, channels, sampleRate, encoding, isSigned, bigEndian
    
    float sampleRates[] = {-1.0, 8000.0, 11025.0, 16000.0, 22050.0, 32000.0, 44100.0, 48000.0, 88200.0, 96000.0};
    int channels[] = {-1, 1, 2};
    int bits[] = {-1, 8, 16, 32};
    
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 3; c++) {
            for (int b = 0; b < 4; b++) {
                int frameSize = (channels[c] == -1 || bits[b] == -1) ? -1 : ((bits[b] + 7) / 8 * channels[c]);
                
                if (bits[b] == -1 || bits[b] == 16) {
                    // 16-bit signed little endian (or any-bit signed)
                    DAUDIO_AddAudioFormat(creator, bits[b], frameSize, channels[c], sampleRates[r], DAUDIO_PCM, TRUE, FALSE);
                    // 16-bit signed big endian
                    DAUDIO_AddAudioFormat(creator, bits[b], frameSize, channels[c], sampleRates[r], DAUDIO_PCM, TRUE, TRUE);
                }
                
                if (bits[b] == -1 || bits[b] == 8) {
                    // 8-bit unsigned
                    DAUDIO_AddAudioFormat(creator, bits[b], frameSize, channels[c], sampleRates[r], DAUDIO_PCM, FALSE, FALSE);
                }
                
                if (bits[b] == -1 || bits[b] == 32) {
                    // 32-bit float
                    DAUDIO_AddAudioFormat(creator, bits[b], frameSize, channels[c], sampleRates[r], DAUDIO_PCM, TRUE, FALSE);
                }
            }
        }
    }
}

void* DAUDIO_Open(INT32 mixerIndex, INT32 deviceID, int isSource,
                  int encoding, float sampleRate, int sampleSizeInBits,
                  int frameSize, int channels,
                  int isSigned, int isBigEndian, int bufferSizeInBytes) {
    
    if (SDL_WasInit(SDL_INIT_AUDIO) == 0) {
        SDL_InitSubSystem(SDL_INIT_AUDIO);
    }

    SDL_AudioSpec desired, obtained;
    SDL_zero(desired);
    
    desired.freq = (int)sampleRate;
    desired.channels = channels;
    desired.samples = 1024; // Reasonable default for latency
    desired.callback = NULL; // We'll use SDL_QueueAudio

    if (sampleSizeInBits == 8) {
        desired.format = isSigned ? AUDIO_S8 : AUDIO_U8;
    } else if (sampleSizeInBits == 16) {
        if (isBigEndian) {
            desired.format = isSigned ? AUDIO_S16MSB : AUDIO_U16MSB;
        } else {
            desired.format = isSigned ? AUDIO_S16LSB : AUDIO_U16LSB;
        }
    } else if (sampleSizeInBits == 32) {
        // Assume float if 32-bit for SDL, although it could be S32
        desired.format = isBigEndian ? AUDIO_F32MSB : AUDIO_F32LSB;
    } else {
        return NULL; // Unsupported by this simple wrapper
    }

    const char* devName = NULL;
    if (deviceID > 0) {
        devName = SDL_GetAudioDeviceName(deviceID - 1, isSource ? 0 : 1);
    }

    SDL_AudioDeviceID sdl_id = SDL_OpenAudioDevice(devName, isSource ? 0 : 1, &desired, &obtained, 0);
    if (sdl_id == 0) {
        return NULL;
    }

    SDL_AudioInfo* info = (SDL_AudioInfo*)malloc(sizeof(SDL_AudioInfo));
    if (!info) {
        SDL_CloseAudioDevice(sdl_id);
        return NULL;
    }
    
    info->deviceID = sdl_id;
    info->spec = obtained;
    info->isSource = isSource;
    info->bufferSize = bufferSizeInBytes;
    info->frameSize = frameSize;
    info->byte_position = 0;
    info->running = SDL_FALSE;
    
    return info;
}

int DAUDIO_Start(void* id, int isSource) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    SDL_PauseAudioDevice(info->deviceID, 0);
    info->running = SDL_TRUE;
    return TRUE;
}

int DAUDIO_Stop(void* id, int isSource) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    SDL_PauseAudioDevice(info->deviceID, 1);
    info->running = SDL_FALSE;
    return TRUE;
}

void DAUDIO_Close(void* id, int isSource) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    SDL_CloseAudioDevice(info->deviceID);
    free(info);
}

int DAUDIO_Write(void* id, char* data, int byteSize) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    if (SDL_QueueAudio(info->deviceID, data, byteSize) == 0) {
        info->byte_position += byteSize;
        return byteSize;
    }
    return -1;
}

int DAUDIO_Read(void* id, char* data, int byteSize) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    Uint32 read = SDL_DequeueAudio(info->deviceID, data, byteSize);
    info->byte_position += read;
    return (int)read;
}

int DAUDIO_GetBufferSize(void* id, int isSource) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    return info->bufferSize;
}

int DAUDIO_StillDraining(void* id, int isSource) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    if (isSource) {
        return SDL_GetQueuedAudioSize(info->deviceID) > 0;
    }
    return FALSE;
}

int DAUDIO_Flush(void* id, int isSource) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    SDL_ClearQueuedAudio(info->deviceID);
    return TRUE;
}

int DAUDIO_GetAvailable(void* id, int isSource) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    if (isSource) {
        int queued = SDL_GetQueuedAudioSize(info->deviceID);
        int available = info->bufferSize - queued;
        return (available < 0) ? 0 : available;
    } else {
        return SDL_GetQueuedAudioSize(info->deviceID);
    }
}

INT64 DAUDIO_GetBytePosition(void* id, int isSource, INT64 javaBytePos) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    // This is a rough estimate. SDL2 doesn't easily give us the exact hardware play position 
    // when using the queue API without more complex tracking.
    // For now, return what we've queued minus what's still in the queue.
    if (isSource) {
        return info->byte_position - SDL_GetQueuedAudioSize(info->deviceID);
    } else {
        return info->byte_position;
    }
}

void DAUDIO_SetBytePosition(void* id, int isSource, INT64 javaBytePos) {
    SDL_AudioInfo* info = (SDL_AudioInfo*)id;
    info->byte_position = (Uint64)javaBytePos;
}

int DAUDIO_RequiresServicing(void* id, int isSource) {
    return FALSE;
}

void DAUDIO_Service(void* id, int isSource) {
}

#endif // USE_DAUDIO
