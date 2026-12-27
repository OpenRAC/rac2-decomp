#ifndef STRUCTS_CAMERA_FOLLOW_CAMERA_HIDE_OBSTRUCTIONS_H
#define STRUCTS_CAMERA_FOLLOW_CAMERA_HIDE_OBSTRUCTIONS_H

#include "common.h"

typedef struct {
    char pad[16];
    float pos[4];
    char pad20[4];
    struct { char pad[16]; int value; } *info;
    char pad28[112];
    int visible;
    char pad9C[14];
    short type;
} Moby243;

typedef struct {
    char pad[44];
    float distance;
} Move243;

typedef struct {
    char pad[48];
    float offset;
    short timer;
    char gap[4];
    short flag;
    char gap2[16];
    short counter, locked;
} FollowCameraHideState;

#endif
