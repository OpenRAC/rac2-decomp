#ifndef PVARS_GLOWING_ORB_H
#define PVARS_GLOWING_ORB_H

#include "common.h"
#include "structs/vector.h"

/*
 * Its update: glowing_orb_update.
 */
typedef struct GlowingOrbVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 timer4;
    /* 0x06 */ s16 timer6;
    /* 0x08 */ s16 timer8;
    /* 0x0A */ s16 timer_a;
    /* 0x0C */ f32 rot_c;
    /* 0x10 */ f32 rot10;
    /* 0x14 */ s32 timer14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ Vec4 saved;
    /* 0x30 */ Vec4 velocity;
    /* 0x30 */ u8 pad_30[0x8];
    /* 0x38 */ f32 unk_38;
} GlowingOrbVars;

#endif /* PVARS_GLOWING_ORB_H */
