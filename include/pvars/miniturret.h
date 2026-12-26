#ifndef PVARS_MINITURRET_H
#define PVARS_MINITURRET_H

#include "common.h"

struct Moby;

/*
 * Class 4966 (MOBY_CLASS_MINITURRET).
 * Its update: miniturret_glove_update, miniturret_update.
 */
typedef struct MiniturretVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ s32 timer_20;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ s32 timer_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ u8 unk_4E;
    /* 0x4F */ u8 unk_4F;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 timer_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ struct Moby *target;
    /* 0x6C */ s32 counter;
    /* 0x70 */ void *attached;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
} MiniturretVars;

#endif /* PVARS_MINITURRET_H */
