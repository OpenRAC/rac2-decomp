#ifndef PVARS_BANNER_H
#define PVARS_BANNER_H

#include "structs/wobble_curve.h"

/*
 * Class 4626.
 * Its update: banner_update.
 */
typedef struct BannerVars {
    /* 0x000 */ WobbleCurve ribbons[2];
    /* 0x140 */ f32 position[4];
    /* 0x150 */ f32 phase;
    /* 0x154 */ f32 bob_offset;
    /* 0x158 */ f32 progress;
    /* 0x15C */ f32 rise;
    /* 0x160 */ s32 end_points[2]; /* of the ribbons, into g_emitter_offset_vectors */
    /* 0x168 */ u8 pad_168[0x8];
} BannerVars;

typedef char BannerVarsSizeCheck[(sizeof(BannerVars) == 0x170) ? 1 : -1];

#endif /* PVARS_BANNER_H */
