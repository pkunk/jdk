/*
 * SDL-based implementation of libjsound for Linux (Ports).
 */

#include "Ports.h"

#if USE_PORTS == TRUE

INT32 PORT_GetPortMixerCount() {
    return 1;
}

INT32 PORT_GetPortMixerDescription(INT32 mixerIndex, PortMixerDescription* description) {
    if (mixerIndex == 0) {
        strncpy(description->name, "SDL Port Mixer", PORT_STRING_LENGTH - 1);
        strncpy(description->vendor, "SDL Community", PORT_STRING_LENGTH - 1);
        strncpy(description->description, "SDL Port Mixer", PORT_STRING_LENGTH - 1);
        strncpy(description->version, "2.0", PORT_STRING_LENGTH - 1);
        return TRUE;
    }
    return FALSE;
}

void* PORT_Open(INT32 mixerIndex) {
    if (mixerIndex == 0) {
        return (void*) 1;
    }
    return NULL;
}

void PORT_Close(void* id) {
}

INT32 PORT_GetPortCount(void* id) {
    return 0;
}

INT32 PORT_GetPortType(void* id, INT32 portIndex) {
    return 0;
}

INT32 PORT_GetPortName(void* id, INT32 portIndex, char* name, INT32 len) {
    return FALSE;
}

void PORT_GetControls(void* id, INT32 portIndex, PortControlCreator* creator) {
}

float PORT_GetFloatValue(void* controlID) {
    return 0.0f;
}

INT32 PORT_GetIntValue(void* controlIDV) {
    return 0;
}

void PORT_SetFloatValue(void* controlID, float value) {
}

void PORT_SetIntValue(void* controlIDV, INT32 value) {
}

#endif // USE_PORTS
