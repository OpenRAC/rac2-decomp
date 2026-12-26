#ifndef PVARS_SNIVELAK_MISSILE_H
#define PVARS_SNIVELAK_MISSILE_H

#include "common.h"

/*
 * Class 3918.
 * Its update: snivelak_missile_update.
 */
typedef struct SnivelakMissileVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 speed;
    /* 0x54 */ u8 pad_54[0x14];
    /* 0x68 */ s32 unk_68;
} SnivelakMissileVars;

#endif /* PVARS_SNIVELAK_MISSILE_H */
