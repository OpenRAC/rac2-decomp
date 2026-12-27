#ifndef PVARS_NANOTECH_UPGRADE_H
#define PVARS_NANOTECH_UPGRADE_H

#include "common.h"

/* Moby.state */
enum NanotechUpgradeState {
    NANOTECH_UPGRADE_WAITS = 1,
    NANOTECH_UPGRADE_IS_TAKEN = 2
};

/*
 * Class 4548 (MOBY_CLASS_NANOTECH_UPGRADE).
 * Its update: nanotech_upgrade_update.
 */
typedef struct NanotechUpgradeVars {
    /* 0x00 */ s32 flag_index;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ f32 phase[4];
    /* 0x20 */ f32 rate[4];
    /* 0x30 */ s32 alpha[4];
    /* 0x40 */ f32 size[4];
    /* 0x50 */ f32 spin[4];
} NanotechUpgradeVars;

typedef char NanotechUpgradeVarsSizeCheck[(sizeof(NanotechUpgradeVars) == 0x60) ? 1 : -1];

#endif /* PVARS_NANOTECH_UPGRADE_H */
