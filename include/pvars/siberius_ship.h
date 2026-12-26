#ifndef PVARS_SIBERIUS_SHIP_H
#define PVARS_SIBERIUS_SHIP_H

#include "structs/moby_blocks.h"

/*
 * Classes 4569, 4570, 4571, 4572, 4573.
 * Its update: siberius_ship_update.
 */
typedef struct SiberiusShipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x20];
    /* 0x040 */ f32 unk_040[4];
    /* 0x050 */ u8 pad_050[0xC];
    /* 0x05C */ s32 unk_05C;
    /* 0x060 */ u8 pad_060[0x30];
    /* 0x090 */ s32 pathid;
    /* 0x094 */ u8 pad_094[0x30];
    /* 0x0C4 */ s32 unk_0C4;
    /* 0x0C8 */ s32 unk_0C8;
    /* 0x0CC */ s32 tie_group;
    /* 0x0D0 */ s32 mode;
    /* 0x0D4 */ u8 pad_0D4[0x4];
    /* 0x0D8 */ void *unk_0D8;
    /* 0x0DC */ u8 pad_0DC[0x4];
    /* 0x0E0 */ s32 unk_0E0;
    /* 0x0E4 */ u8 pad_0E4[0x10];
    /* 0x0F4 */ void *unk_0F4;
    /* 0x0F8 */ Moby *target_F8;
    /* 0x0FC */ void *unk_0FC;
    /* 0x100 */ Moby *target_100;
    /* 0x104 */ u8 pad_104[0x18];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ u8 pad_120[0x80];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ s32 sound;
    /* 0x1B0 */ u8 pad_1B0[0x1510];
    /* 0x16C0 */ void *attachment;
    /* 0x16C4 */ f32 unk_16C4;
    /* 0x16C8 */ f32 unk_16C8;
    /* 0x16CC */ s32 sound_id;
} SiberiusShipVars;

typedef char SiberiusShipVarsSizeCheck[(sizeof(SiberiusShipVars) == 0x16D0) ? 1 : -1];

#endif /* PVARS_SIBERIUS_SHIP_H */
