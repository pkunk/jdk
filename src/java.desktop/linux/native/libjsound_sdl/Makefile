#
# Simple Makefile to build libjsound SDL version
#

JDK_HOME ?= ../../../../..
SRC_SHARE := $(JDK_HOME)/src/java.desktop/share/native/libjsound
SRC_LINUX := $(JDK_HOME)/src/java.desktop/linux/native/libjsound
SRC_SDL   := .

CC = gcc
CFLAGS = -O2 -fPIC -shared \
         -DX_PLATFORM=X_LINUX \
         -DUSE_PORTS=TRUE \
         -DUSE_DAUDIO=TRUE \
         -DUSE_PLATFORM_MIDI_OUT=TRUE \
         -DUSE_PLATFORM_MIDI_IN=TRUE \
         -I$(SRC_SHARE) \
         -I$(SRC_LINUX) \
         -I$(SRC_SDL) \
         -I$(JDK_HOME)/src/java.base/share/native/include \
         -I$(JDK_HOME)/src/java.base/unix/native/include \
         -I$(JDK_HOME)/src/java.base/share/native/libjava \
         -I$(JDK_HOME)/src/java.base/unix/native/libjava \
         -I$(JDK_HOME)/build/linux-x86_64-server-release/support/headers/java.desktop \
         $(shell pkg-config --cflags sdl2)

LIBS = $(shell pkg-config --libs sdl2)

SRCS = $(SRC_SHARE)/DirectAudioDevice.c \
       $(SRC_SHARE)/DirectAudioDeviceProvider.c \
       $(SRC_SHARE)/MidiInDevice.c \
       $(SRC_SHARE)/MidiInDeviceProvider.c \
       $(SRC_SHARE)/MidiOutDevice.c \
       $(SRC_SHARE)/MidiOutDeviceProvider.c \
       $(SRC_SHARE)/PlatformMidi.c \
       $(SRC_SHARE)/PortMixer.c \
       $(SRC_SHARE)/PortMixerProvider.c \
       $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_CommonUtils.c \
       $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_PCM.c \
       $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_Midi.c \
       $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_Ports.c

OBJS = DirectAudioDevice.o \
       DirectAudioDeviceProvider.o \
       MidiInDevice.o \
       MidiInDeviceProvider.o \
       MidiOutDevice.o \
       MidiOutDeviceProvider.o \
       PlatformMidi.o \
       PortMixer.o \
       PortMixerProvider.o \
       PLATFORM_API_LinuxOS_SDL_CommonUtils.o \
       PLATFORM_API_LinuxOS_SDL_PCM.o \
       PLATFORM_API_LinuxOS_SDL_Midi.o \
       PLATFORM_API_LinuxOS_SDL_Ports.o

LIB = libjsound.so

all: $(LIB)

$(LIB): $(OBJS)
	$(CC) -shared -o $@ $(OBJS) $(LIBS)

DirectAudioDevice.o: $(SRC_SHARE)/DirectAudioDevice.c
	$(CC) $(CFLAGS) -c $< -o $@

DirectAudioDeviceProvider.o: $(SRC_SHARE)/DirectAudioDeviceProvider.c
	$(CC) $(CFLAGS) -c $< -o $@

MidiInDevice.o: $(SRC_SHARE)/MidiInDevice.c
	$(CC) $(CFLAGS) -c $< -o $@

MidiInDeviceProvider.o: $(SRC_SHARE)/MidiInDeviceProvider.c
	$(CC) $(CFLAGS) -c $< -o $@

MidiOutDevice.o: $(SRC_SHARE)/MidiOutDevice.c
	$(CC) $(CFLAGS) -c $< -o $@

MidiOutDeviceProvider.o: $(SRC_SHARE)/MidiOutDeviceProvider.c
	$(CC) $(CFLAGS) -c $< -o $@

PlatformMidi.o: $(SRC_SHARE)/PlatformMidi.c
	$(CC) $(CFLAGS) -c $< -o $@

PortMixer.o: $(SRC_SHARE)/PortMixer.c
	$(CC) $(CFLAGS) -c $< -o $@

PortMixerProvider.o: $(SRC_SHARE)/PortMixerProvider.c
	$(CC) $(CFLAGS) -c $< -o $@

PLATFORM_API_LinuxOS_SDL_CommonUtils.o: $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_CommonUtils.c
	$(CC) $(CFLAGS) -c $< -o $@

PLATFORM_API_LinuxOS_SDL_PCM.o: $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_PCM.c
	$(CC) $(CFLAGS) -c $< -o $@

PLATFORM_API_LinuxOS_SDL_Midi.o: $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_Midi.c
	$(CC) $(CFLAGS) -c $< -o $@

PLATFORM_API_LinuxOS_SDL_Ports.o: $(SRC_SDL)/PLATFORM_API_LinuxOS_SDL_Ports.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(LIB)

.PHONY: all clean
