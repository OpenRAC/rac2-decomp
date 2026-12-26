#ifndef PVARS_PULSING_LIGHT_H
#define PVARS_PULSING_LIGHT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 658.
 * Its update: pulsing_l09_light_update.
 */
typedef struct PulsingLightVars {
    /* 0x00 */ f32 spread_x;
    /* 0x04 */ f32 spread_y;
    /* 0x08 */ f32 spread_z;
    /* 0x0C */ s32 lowest_scale;
    /* 0x10 */ f32 origin[4];
    /* 0x20 */ s32 linked_moby;
    /* 0x24 */ s32 light_flags;
    /* 0x28 */ s16 life;
    /* 0x2A */ u8 strength;
    /* 0x2B */ u8 pad_2B[0x1];
    /* 0x2C */ u8 keyframe_count;
    /* 0x2D */ u8 keyframe;
    /* 0x2E */ s8 light_slot;
    /* 0x2F */ u8 keyframe_time;
    /* 0x30 */ s32 keyframe_delay;
    /* 0x34 */ struct Moby *attached_moby;
    /* 0x38 */ u8 pad_38[0x48];
} PulsingLightVars;

typedef char PulsingLightVarsSizeCheck[(sizeof(PulsingLightVars) == 0x80) ? 1 : -1];

#endif /* PVARS_PULSING_LIGHT_H */
