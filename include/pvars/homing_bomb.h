#ifndef PVARS_HOMING_BOMB_H
#define PVARS_HOMING_BOMB_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct HomingBombVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x3A];
    /* 0x60 */ f32 rest_yaw;
    /* 0x64 */ f32 unk_64;
} HomingBombVars;

#endif /* PVARS_HOMING_BOMB_H */
