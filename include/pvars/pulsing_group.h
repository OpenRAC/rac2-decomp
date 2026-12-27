#ifndef PVARS_PULSING_GROUP_H
#define PVARS_PULSING_GROUP_H

#include "common.h"

/*
 * Its update: pulsing_group_update.
 */
typedef struct PulsingGroupVars {
    /* 0x000 */ u8 pad_000[0x344];
    /* 0x344 */ f32 unk_344;
    /* 0x348 */ f32 unk_348;
    /* 0x34C */ f32 f34_c;
    /* 0x350 */ s32 unk_350;
} PulsingGroupVars;

#endif /* PVARS_PULSING_GROUP_H */
