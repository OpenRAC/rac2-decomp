#ifndef PVARS_SND_EMITTER_H
#define PVARS_SND_EMITTER_H

#include "common.h"

/*
 * Class 2563.
 * Its update: snd_emitter_update.
 */
typedef struct SndEmitterVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 pad_0A[0x6];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 damage;
    /* 0x15 */ u8 pad_15[0x3];
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ u8 pad_1C[0x44];
    /* 0x60 */ f32 local_offset[4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 pad_74[0x4];
    /* 0x78 */ s16 key;
    /* 0x7A */ s8 unk_7A;
    /* 0x7B */ u8 pad_7B[0x1];
    /* 0x7C */ s8 unk_7C;
    /* 0x7D */ u8 pad_7D[0x3];
    /* 0x80 */ f32 local_rotation[4];
    /* 0x90 */ u8 pad_90[0x20];
    /* 0xB0 */ s32 target_index;
    /* 0xB4 */ s32 cooldown;
    /* 0xB8 */ u8 pad_B8[0x4];
    /* 0xBC */ s32 is_silent;
    /* 0xC0 */ s16 voice_index;
    /* 0xC2 */ u8 pad_C2[0xE];
} SndEmitterVars;

typedef char SndEmitterVarsSizeCheck[(sizeof(SndEmitterVars) == 0xD0) ? 1 : -1];

#endif /* PVARS_SND_EMITTER_H */
