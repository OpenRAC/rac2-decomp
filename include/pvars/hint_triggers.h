#ifndef PVARS_HINT_TRIGGERS_H
#define PVARS_HINT_TRIGGERS_H

#include "common.h"

/*
 * Class 3110.
 * Its update: barlow_hint_triggers_update.
 */
typedef struct HintTriggersVars {
    /* 0x00 */ s32 cuboid_index_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 cuboid_index_0C;
    /* 0x10 */ s32 frames;
    /* 0x14 */ s32 cuboid_index_14;
    /* 0x18 */ s32 inside_frames;
    /* 0x1C */ s32 linked_moby;
    /* 0x20 */ s32 cuboid_index_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 cuboid_index_28;
    /* 0x2C */ s32 cuboid_index_2C;
    /* 0x30 */ f32 hint_position[4];
    /* 0x40 */ s32 cuboid_index_40;
    /* 0x44 */ s32 cuboid_index_44;
    /* 0x48 */ s32 cuboid_index_48;
    /* 0x4C */ u8 pad_4C[0x4];
} HintTriggersVars;

typedef char HintTriggersVarsSizeCheck[(sizeof(HintTriggersVars) == 0x50) ? 1 : -1];

#endif /* PVARS_HINT_TRIGGERS_H */
