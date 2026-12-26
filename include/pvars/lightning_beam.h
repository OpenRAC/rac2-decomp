#ifndef PVARS_LIGHTNING_BEAM_H
#define PVARS_LIGHTNING_BEAM_H

#include "structs/vector.h"
#include "common.h"

/*
 * Class 3815.
 * Its update: lightning_beam_machine_update.
 */
typedef struct LightningBeamVars {
    /* 0x000 */ s32 idx;
    /* 0x004 */ u16 on_frames;
    /* 0x006 */ s16 starts_on;
    /* 0x008 */ s16 unk_008;
    /* 0x00A */ s16 unk_00A;
    /* 0x00C */ u16 off_frames;
    /* 0x00E */ u8 pad_00E[0x2];
    /* 0x010 */ u16 timer;
    /* 0x012 */ s16 fade_frames;
    /* 0x014 */ u8 pad_014[0x4];
    /* 0x018 */ u8 cnt[8];
    /* 0x020 */ Vec4 pts[32];
    /* 0x220 */ Vec4 unk_220[32];
    /* 0x420 */ u8 pad_420[0x200];
    /* 0x620 */ s32 unk_620;
    /* 0x624 */ f32 radius;
    /* 0x628 */ s32 is_silent;
    /* 0x62C */ u8 pad_62C[0x24];
    /* 0x650 */ f32 rotation[3];
    /* 0x65C */ u8 pad_65C[0x4];
} LightningBeamVars;

typedef char LightningBeamVarsSizeCheck[(sizeof(LightningBeamVars) == 0x660) ? 1 : -1];

#endif /* PVARS_LIGHTNING_BEAM_H */
