#ifndef PVARS_HRUGIS_BEAM_H
#define PVARS_HRUGIS_BEAM_H

#include "structs/moby_blocks.h"

/*
 * Class 3262.
 * Its update: hrugis_beam_update.
 */
typedef struct HrugisBeamVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 linked_moby;
    /* 0x264 */ u8 pad_264[0x4];
    /* 0x268 */ s32 is_leaving;
    /* 0x26C */ s32 joint_index;
    /* 0x270 */ f32 scroll[2];
    /* 0x278 */ u8 pad_278[0x4];
    /* 0x27C */ f32 angle;
} HrugisBeamVars;

typedef char HrugisBeamVarsSizeCheck[(sizeof(HrugisBeamVars) == 0x280) ? 1 : -1];

#endif /* PVARS_HRUGIS_BEAM_H */
