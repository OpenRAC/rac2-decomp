#ifndef PVARS_GORN_PATH_MOVER_H
#define PVARS_GORN_PATH_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Class 4630.
 * Its update: UpdateGornPathMover.
 */
typedef struct GornPathMoverVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ s32 is_dying;
    /* 0x268 */ s32 path;
    /* 0x26C */ s32 point_index;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 fire_delay;
    /* 0x278 */ f32 target_distance;
    /* 0x27C */ u8 pad_27C[0x4];
} GornPathMoverVars;

typedef char GornPathMoverVarsSizeCheck[(sizeof(GornPathMoverVars) == 0x280) ? 1 : -1];

#endif /* PVARS_GORN_PATH_MOVER_H */
