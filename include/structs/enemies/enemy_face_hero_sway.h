#ifndef STRUCTS_ENEMIES_ENEMY_FACE_HERO_SWAY_H
#define STRUCTS_ENEMIES_ENEMY_FACE_HERO_SWAY_H

#include "common.h"

typedef union {
    u8 pad[0x318];
    struct { u8 pad0[0x298]; float yaw; u8 pad1[0x314 - 0x29C]; float pitch; } aim;
} AimState;

#endif
