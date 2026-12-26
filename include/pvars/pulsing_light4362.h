#ifndef PVARS_PULSING_LIGHT4362_H
#define PVARS_PULSING_LIGHT4362_H

#include "structs/moby_blocks.h"

/*
 * Class 4362.
 * Its update: pulsing_l10_light_update.
 */
typedef struct PulsingLight4362Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ f32 phase;
    /* 0x26C */ u8 pad_26C[0x4];
} PulsingLight4362Vars;

typedef char PulsingLight4362VarsSizeCheck[(sizeof(PulsingLight4362Vars) == 0x270) ? 1 : -1];

#endif /* PVARS_PULSING_LIGHT4362_H */
