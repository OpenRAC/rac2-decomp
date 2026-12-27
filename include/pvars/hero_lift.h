#ifndef PVARS_HERO_LIFT_H
#define PVARS_HERO_LIFT_H

#include "common.h"

/*
 * Class 2375.
 * Its update: hero_lift_update.
 */
typedef struct HeroLiftVars {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ u8 timer_a;
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u8 timer_b;
    /* 0x4B */ u8 p4_b[5];
    /* 0x50 */ s32 path;
    /* 0x54 */ s32 active;
    /* 0x58 */ s32 point;
    /* 0x5C */ s32 timeout;
    /* 0x60 */ f32 turn;
    /* 0x64 */ f32 home_z;
    /* 0x68 */ f32 speed;
    /* 0x6C */ s32 wait;
    /* 0x70 */ f32 path_z;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 range;
    /* 0x7C */ s32 outside_wait;
    /* 0x80 */ s32 inside_wait;
} HeroLiftVars;

#endif /* PVARS_HERO_LIFT_H */
