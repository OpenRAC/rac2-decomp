#ifndef PVARS_TUBE_H
#define PVARS_TUBE_H

#include "common.h"

/*
 * Class 2437 (MOBY_CLASS_TUBE_START).
 * Its update: tube_start_update.
 */
typedef struct TubeVars {
    /* 0x00 */ s32 exit_index;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 needs_group_flag;
    /* 0x0C */ s32 sets_group_flag;
    /* 0x10 */ s32 camera;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 blend;
    /* 0x1C */ f32 hero_blend;
    /* 0x20 */ s32 glow_color;
    /* 0x24 */ f32 velocity[3];
    /* 0x30 */ f32 spin;
    /* 0x34 */ f32 first_amount;
    /* 0x38 */ f32 second_amount;
    /* 0x3C */ f32 third_amount;
} TubeVars;

typedef char TubeVarsSizeCheck[(sizeof(TubeVars) == 0x40) ? 1 : -1];

#endif /* PVARS_TUBE_H */
