#ifndef PVARS_SNIVELAK_MISSILE_H
#define PVARS_SNIVELAK_MISSILE_H

#include "structs/vector.h"
#include "common.h"

/*
 * Class 3918.
 * Its update: snivelak_missile_update.
 */
typedef struct SnivelakMissileVars {
    /* 0x00 */ Vec4 point[4];
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ f32 speed;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ u8 gap5_c[12];
    /* 0x68 */ s32 sound;
} SnivelakMissileVars;

#endif /* PVARS_SNIVELAK_MISSILE_H */
