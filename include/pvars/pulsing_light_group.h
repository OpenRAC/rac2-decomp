#ifndef PVARS_PULSING_LIGHT_GROUP_H
#define PVARS_PULSING_LIGHT_GROUP_H

#include "common.h"

/*
 * Class 4447.
 * Its update: pulsing_light_group_update.
 */
typedef struct PulsingLightGroupVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 period;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 color_a;
    /* 0x2C */ s32 color_b;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
} PulsingLightGroupVars;

typedef char PulsingLightGroupVarsSizeCheck[(sizeof(PulsingLightGroupVars) == 0x40) ? 1 : -1];

#endif /* PVARS_PULSING_LIGHT_GROUP_H */
