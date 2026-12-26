#ifndef PVARS_DAMOSEL_TRIGGERED_MOVER_H
#define PVARS_DAMOSEL_TRIGGERED_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Class 4333.
 * Its update: triggered_l18_mover_update.
 */
typedef struct DamoselTriggeredMoverVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 unk_91;
    /* 0x92 */ u8 unk_92;
    /* 0x93 */ u8 unk_93;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
} DamoselTriggeredMoverVars;

typedef char DamoselTriggeredMoverVarsSizeCheck[(sizeof(DamoselTriggeredMoverVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_DAMOSEL_TRIGGERED_MOVER_H */
