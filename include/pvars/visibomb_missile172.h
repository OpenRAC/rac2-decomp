#ifndef PVARS_VISIBOMB_MISSILE172_H
#define PVARS_VISIBOMB_MISSILE172_H

#include "common.h"

/*
 * Class 172 (MOBY_CLASS_VISIBOMB_MISSILE).
 * Its update: visibomb_missile_update.
 */
typedef struct VisibombMissile172Vars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 camera_shake;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 life;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 camera_roll;
} VisibombMissile172Vars;

#endif /* PVARS_VISIBOMB_MISSILE172_H */
