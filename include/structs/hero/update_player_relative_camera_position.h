#ifndef STRUCTS_HERO_UPDATE_PLAYER_RELATIVE_CAMERA_POSITION_H
#define STRUCTS_HERO_UPDATE_PLAYER_RELATIVE_CAMERA_POSITION_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    char pad[0x18];
    char *hit;
    int count;
    Vec4 point, position;
} CameraCollision;

#endif
