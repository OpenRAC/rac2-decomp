#ifndef PVARS_CRATE_DROP_LOOT_H
#define PVARS_CRATE_DROP_LOOT_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum CrateDropLootState {
    CRATE_STANDS = 1,
    CRATE_BREAKS = 3,
    CRATE_BURNS = 5, /* an explosive crate */
    CRATE_IS_GONE = 6 /* until it comes back */
};

/*
 * Classes 500 (MOBY_CLASS_CRATE), 501 (MOBY_CLASS_NANOTECH_CRATE), 505 (MOBY_CLASS_EXPLOSIVE_CRATE), 511
 * (MOBY_CLASS_AMMO_CRATE), 512 (MOBY_CLASS_PURPLE_NANOTECH_CRATE).
 * Its update: CrateUpdate.
 */
typedef struct CrateDropLootVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x40];
    /* 0x090 */ f32 velocity[4];
    /* 0x0A0 */ Moby *above;
    /* 0x0A4 */ Moby *below;
    /* 0x0A8 */ s32 unk_0A8;
    /* 0x0AC */ s32 flags;
    /* 0x0B0 */ f32 height;
    /* 0x0B4 */ s32 frame;
    /* 0x0B8 */ s64 saved_color;
    /* 0x0C0 */ u8 pad_0C0[0x6];
    /* 0x0C6 */ s16 unk_0C6;
    /* 0x0C8 */ u8 respawns;
    /* 0x0C9 */ u8 respawn_timer;
    /* 0x0CA */ u8 burst_frame;
    /* 0x0CB */ u8 unk_0CB;
    /* 0x0CC */ s32 unk_0CC;
    /* 0x0D0 */ f32 attach_offset[4];
    /* 0x0E0 */ f32 attach_rotation[4];
    /* 0x0F0 */ void *attachment;
    /* 0x0F4 */ f32 lift;
    /* 0x0F8 */ u8 pad_0F8[0x4];
    /* 0x0FC */ void *linked;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 pad_104[0xC];
} CrateDropLootVars;

typedef char CrateDropLootVarsSizeCheck[(sizeof(CrateDropLootVars) == 0x110) ? 1 : -1];

#endif /* PVARS_CRATE_DROP_LOOT_H */
