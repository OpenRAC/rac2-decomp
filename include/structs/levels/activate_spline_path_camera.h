#ifndef STRUCTS_LEVELS_ACTIVATE_SPLINE_PATH_CAMERA_H
#define STRUCTS_LEVELS_ACTIVATE_SPLINE_PATH_CAMERA_H

#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"

typedef struct {
    f32 stiffness, damping;
    u8 pad[8];
    Vec4 value;
} PathSpring;

typedef struct {
    s32 a, b;
    f32 distance, angleDistance;
    s32 c;
    s16 d, duration;
} PathMotion;

typedef struct {
    PathSpring position, rotation;
    PathMotion motion;
    PathCameraZoom marks;
} PathState;

typedef struct {
    s32 count;
    u8 pad[12];
    Vec4 points[1];
} PathRecord;

typedef struct {
    Vec4 transform[4];
    u8 pad40[0x30];
    PathState *state;
    u8 pad74[0x10];
    s16 config;
} PathObject;

#endif
