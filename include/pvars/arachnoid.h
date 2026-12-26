#ifndef PVARS_ARACHNOID_H
#define PVARS_ARACHNOID_H

#include "structs/moby_blocks.h"

/*
 * Class 2874 (MOBY_CLASS_ARACHNOID).
 * Its update: arachnoid_update.
 */
typedef struct ArachnoidVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ BreakableParts parts;
    /* 0x064 */ u8 pad_064[0xC];
    /* 0x070 */ s16 hit_info;
    /* 0x072 */ u8 pad_072[0xE];
    /* 0x080 */ AimTarget aim;
    /* 0x0A0 */ u8 pad_0A0[0x140];
    /* 0x1E0 */ f32 velocity[4];
    /* 0x1F0 */ u8 pad_1F0[0x60];
    /* 0x250 */ f32 orbit_angle;
    /* 0x254 */ f32 speed;
    /* 0x258 */ s32 has_aim;
    /* 0x25C */ s32 aim_target;
    /* 0x260 */ u8 pad_260[0x10];
    /* 0x270 */ f32 roll;
    /* 0x274 */ u8 pad_274[0x4];
    /* 0x278 */ u32 hits_left;
    /* 0x27C */ u8 pad_27C[0x4];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ u8 pad_28C[0x4];
    /* 0x290 */ s32 sound_index;
    /* 0x294 */ s16 sub_state;
    /* 0x296 */ s16 was_hit;
    /* 0x298 */ s16 move_frames;
    /* 0x29A */ u8 pad_29A[0x86];
} ArachnoidVars;

typedef char ArachnoidVarsSizeCheck[(sizeof(ArachnoidVars) == 0x320) ? 1 : -1];

#endif /* PVARS_ARACHNOID_H */
