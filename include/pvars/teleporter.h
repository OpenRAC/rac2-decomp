#ifndef PVARS_TELEPORTER_H
#define PVARS_TELEPORTER_H

#include "common.h"

/*
 * Class 3168 (MOBY_CLASS_TELEPORTER_2).
 * Its update: teleporter_l02_update.
 */
typedef struct TeleporterVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 selector;
    /* 0x14 */ f32 door_moby;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 distance;
    /* 0x24 */ f32 open_amount;
    /* 0x28 */ u8 pad_28[0x28];
} TeleporterVars;

typedef char TeleporterVarsSizeCheck[(sizeof(TeleporterVars) == 0x50) ? 1 : -1];

#endif /* PVARS_TELEPORTER_H */
