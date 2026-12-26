#ifndef PVARS_TIMED_GROUND_ACTOR_H
#define PVARS_TIMED_GROUND_ACTOR_H

#include "common.h"

/*
 * Class 3705 (MOBY_CLASS_TURRET_SPIDER_BOT).
 * Its update: UpdateTimedGroundActor.
 */
typedef struct TimedGroundActorVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 destination[4];
    /* 0x40 */ f32 normal[4];
    /* 0x50 */ f32 stick_y;
    /* 0x54 */ f32 stick_x;
    /* 0x58 */ f32 radius_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 timer;
    /* 0x64 */ f32 radius_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ f32 charge;
} TimedGroundActorVars;

#endif /* PVARS_TIMED_GROUND_ACTOR_H */
