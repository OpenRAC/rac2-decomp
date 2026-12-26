#ifndef PVARS_PULSING_LIGHT_GROUP_H
#define PVARS_PULSING_LIGHT_GROUP_H

#include "common.h"

/*
 * Class 4447.
 * Its update: pulsing_light_group_update.
 */
typedef struct PulsingLightGroupVars {
    /* 0x00 */ s32 red_a;
    /* 0x04 */ s32 green_a;
    /* 0x08 */ s32 blue_a;
    /* 0x0C */ s32 alpha_a;
    /* 0x10 */ s32 red_b;
    /* 0x14 */ s32 green_b;
    /* 0x18 */ s32 blue_b;
    /* 0x1C */ s32 alpha_b;
    /* 0x20 */ s32 period;
    /* 0x24 */ s32 has_started;
    /* 0x28 */ s32 color_a;
    /* 0x2C */ s32 color_b;
    /* 0x30 */ s32 group;
    /* 0x34 */ u8 pad_34[0xC];
} PulsingLightGroupVars;

typedef char PulsingLightGroupVarsSizeCheck[(sizeof(PulsingLightGroupVars) == 0x40) ? 1 : -1];

#endif /* PVARS_PULSING_LIGHT_GROUP_H */
