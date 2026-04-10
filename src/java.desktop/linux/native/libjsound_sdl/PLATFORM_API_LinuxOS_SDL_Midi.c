/*
 * SDL-based implementation of libjsound for Linux (MIDI).
 */

#include "PlatformMidi.h"

#if (USE_PLATFORM_MIDI_IN == TRUE) || (USE_PLATFORM_MIDI_OUT == TRUE)

char* MIDI_IN_GetErrorStr(INT32 err) {
    return "Unknown error";
}

char* MIDI_OUT_GetErrorStr(INT32 err) {
    return "Unknown error";
}

INT32 MIDI_IN_GetNumDevices() {
    return 0;
}

INT32 MIDI_IN_GetDeviceName(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_IN_GetDeviceVendor(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_IN_GetDeviceDescription(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_IN_GetDeviceVersion(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_IN_OpenDevice(INT32 deviceID, MidiDeviceHandle** handle) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_IN_CloseDevice(MidiDeviceHandle* handle) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_IN_StartDevice(MidiDeviceHandle* handle) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_IN_StopDevice(MidiDeviceHandle* handle) {
    return MIDI_NOT_SUPPORTED;
}

INT64 MIDI_IN_GetTimeStamp(MidiDeviceHandle* handle) {
    return -1;
}

MidiMessage* MIDI_IN_GetMessage(MidiDeviceHandle* handle) {
    return NULL;
}

void MIDI_IN_ReleaseMessage(MidiDeviceHandle* handle, MidiMessage* msg) {
}

INT32 MIDI_OUT_GetNumDevices() {
    return 0;
}

INT32 MIDI_OUT_GetDeviceName(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_OUT_GetDeviceVendor(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_OUT_GetDeviceDescription(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_OUT_GetDeviceVersion(INT32 deviceID, char* name, UINT32 nameLength) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_OUT_OpenDevice(INT32 deviceID, MidiDeviceHandle** handle) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_OUT_CloseDevice(MidiDeviceHandle* handle) {
    return MIDI_NOT_SUPPORTED;
}

INT64 MIDI_OUT_GetTimeStamp(MidiDeviceHandle* handle) {
    return -1;
}

INT32 MIDI_OUT_SendShortMessage(MidiDeviceHandle* handle, UINT32 packedMsg, UINT32 timestamp) {
    return MIDI_NOT_SUPPORTED;
}

INT32 MIDI_OUT_SendLongMessage(MidiDeviceHandle* handle, UBYTE* data, UINT32 size, UINT32 timestamp) {
    return MIDI_NOT_SUPPORTED;
}

#endif
