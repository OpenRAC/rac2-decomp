#ifndef STRUCTS_WEAPONS_PROJECTILE_UPDATE_H
#define STRUCTS_WEAPONS_PROJECTILE_UPDATE_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 destination[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x14];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
} ProjectileVars;

#endif
