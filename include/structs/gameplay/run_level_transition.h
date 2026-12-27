#ifndef STRUCTS_GAMEPLAY_RUN_LEVEL_TRANSITION_H
#define STRUCTS_GAMEPLAY_RUN_LEVEL_TRANSITION_H

#include "common.h"

typedef struct {
    char pad[0x17a0];
    int handles[6];
} TransitionEngine;

typedef struct {
    char pad[0x2c];
    short phase, scene;
} TransitionState;

typedef struct {
    char pad[0x18];
    short requested;
    char pad1[0x142];
    int state;
    int pad2;
    int request;
    char pad3[0x14];
    int playing;
} TransitionAudio;

typedef struct {
    char pad[0x218];
    float near_plane, far_plane, pad2[2], near_intensity, far_intensity;
    int red, green, blue;
} TransitionFog;

typedef struct {
    char pad[0x10];
    unsigned flags;
} TransitionArchive;

typedef struct {
    char pad[0x54];
    char *current;
} TransitionScene;

#endif
