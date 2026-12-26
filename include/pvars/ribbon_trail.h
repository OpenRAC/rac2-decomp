#ifndef PVARS_RIBBON_TRAIL_H
#define PVARS_RIBBON_TRAIL_H

#include "common.h"

/*
 * Class 4524.
 * Its update: ribbon_trail_update.
 */
typedef struct RibbonTrailVars {
    /* 0x00 */ s32 base_color;
    /* 0x04 */ s32 outer_color;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s16 life;
    /* 0x0E */ s16 angle_shift;
    /* 0x10 */ f32 core_width;
    /* 0x14 */ f32 width;
    /* 0x18 */ f32 extend;
    /* 0x1C */ f32 curve_scale;
    /* 0x20 */ void *end_position;
    /* 0x24 */ void *start_position;
    /* 0x28 */ u8 alpha;
    /* 0x29 */ u8 outer_alpha;
    /* 0x2A */ u8 draw_twice;
    /* 0x2B */ u8 use_override;
    /* 0x2C */ s32 timer;
} RibbonTrailVars;

#endif /* PVARS_RIBBON_TRAIL_H */
