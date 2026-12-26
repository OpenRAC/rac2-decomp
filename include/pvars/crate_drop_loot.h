#ifndef PVARS_CRATE_DROP_LOOT_H
#define PVARS_CRATE_DROP_LOOT_H

#include "structs/moby_blocks.h"

/*
 * Classes 500 (MOBY_CLASS_CRATE), 501 (MOBY_CLASS_NANOTECH_CRATE), 505 (MOBY_CLASS_EXPLOSIVE_CRATE), 511
 * (MOBY_CLASS_AMMO_CRATE), 512 (MOBY_CLASS_PURPLE_NANOTECH_CRATE).
 * Its update: CrateUpdate.
 */
typedef struct CrateDropLootVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x76];
    /* 0x0C6 */ s16 unk_0C6;
    /* 0x0C8 */ u8 pad_0C8[0x3];
    /* 0x0CB */ u8 unk_0CB;
    /* 0x0CC */ u8 pad_0CC[0x44];
} CrateDropLootVars;

typedef char CrateDropLootVarsSizeCheck[(sizeof(CrateDropLootVars) == 0x110) ? 1 : -1];

#endif /* PVARS_CRATE_DROP_LOOT_H */
