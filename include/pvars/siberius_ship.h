#ifndef PVARS_SIBERIUS_SHIP_H
#define PVARS_SIBERIUS_SHIP_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Classes 4569, 4570, 4571, 4572, 4573.
 * Its update: siberius_ship_update.
 */
typedef struct SiberiusShipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x20];
    /* 0x040 */ f32 start_rotation[4];
    /* 0x050 */ u8 pad_050[0xC];
    /* 0x05C */ s32 draw_flags;
    /* 0x060 */ u8 pad_060[0x30];
    /* 0x090 */ s32 pathid;
    /* 0x094 */ s32 groups[3];
    /* 0x0A0 */ s32 unk_0A0;
    /* 0x0A4 */ u8 pad_0A4[0x14];
    /* 0x0B8 */ s32 unk_0B8;
    /* 0x0BC */ u8 pad_0BC[0x8];
    /* 0x0C4 */ s32 linked_moby;
    /* 0x0C8 */ s32 checkpoint_index;
    /* 0x0CC */ s32 tie_group;
    /* 0x0D0 */ s32 mode;
    /* 0x0D4 */ s32 music_track;
    /* 0x0D8 */ void *camera;
    /* 0x0DC */ u8 pad_0DC[0x4];
    /* 0x0E0 */ s32 unk_0E0;
    /* 0x0E4 */ u8 pad_0E4[0x10];
    /* 0x0F4 */ struct Moby *ship_part;
    /* 0x0F8 */ Moby *target_F8;
    /* 0x0FC */ void *lift_moby;
    /* 0x100 */ Moby *target_100;
    /* 0x104 */ u8 pad_104[0xC];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 fly_height;
    /* 0x120 */ u8 pad_120[0x80];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ f32 aim_turn;
    /* 0x1AC */ s32 sound;
    /* 0x1B0 */ u8 pad_1B0[0x1500];
    /* 0x16B0 */ f32 unk_16B0;
    /* 0x16B4 */ f32 unk_16B4;
    /* 0x16B8 */ f32 engine_scale;
    /* 0x16BC */ s32 unk_16BC;
    /* 0x16C0 */ struct Moby *attachment;
    /* 0x16C4 */ f32 tilt;
    /* 0x16C8 */ f32 tilt_goal;
    /* 0x16CC */ s32 sound_id;
} SiberiusShipVars;

typedef char SiberiusShipVarsSizeCheck[(sizeof(SiberiusShipVars) == 0x16D0) ? 1 : -1];

#endif /* PVARS_SIBERIUS_SHIP_H */
