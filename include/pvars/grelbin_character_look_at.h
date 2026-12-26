#ifndef PVARS_GRELBIN_CHARACTER_LOOK_AT_H
#define PVARS_GRELBIN_CHARACTER_LOOK_AT_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 4692.
 * Its update: UpdateGrelbinCharacterLookAt.
 */
typedef struct GrelbinCharacterLookAtVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 head_yaw;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 talk_distance;
    /* 0x074 */ u8 pad_074[0xC];
    /* 0x080 */ JointTurn head_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ s16 timer_11E;
    /* 0x120 */ u8 pad_120[0x4];
    /* 0x124 */ s32 linked_moby;
    /* 0x128 */ u8 pad_128[0x8];
} GrelbinCharacterLookAtVars;

typedef char GrelbinCharacterLookAtVarsSizeCheck[(sizeof(GrelbinCharacterLookAtVars) == 0x130) ? 1 : -1];

#endif /* PVARS_GRELBIN_CHARACTER_LOOK_AT_H */
