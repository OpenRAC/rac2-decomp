#ifndef PVARS_NANOTECH_UPGRADE_H
#define PVARS_NANOTECH_UPGRADE_H

#include "common.h"

/*
 * Class 4548 (MOBY_CLASS_NANOTECH_UPGRADE).
 * Its update: nanotech_upgrade_update.
 */
typedef struct NanotechUpgradeVars {
    /* 0x00 */ s32 flag_index;
    /* 0x04 */ u8 pad_04[0x1C];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 spin[4];
} NanotechUpgradeVars;

typedef char NanotechUpgradeVarsSizeCheck[(sizeof(NanotechUpgradeVars) == 0x60) ? 1 : -1];

#endif /* PVARS_NANOTECH_UPGRADE_H */
