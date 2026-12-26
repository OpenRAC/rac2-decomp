#ifndef PVARS_DAMOSEL_ENEMY2_H
#define PVARS_DAMOSEL_ENEMY2_H

#include "structs/moby_blocks.h"

/*
 * Class 2021.
 * Its update: enemy_update_state_machine.
 */
typedef struct DamoselEnemy2Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x40];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x8];
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0xC];
    /* 0x26C */ s16 unk_26C;
    /* 0x26E */ s16 timer_26E;
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ u8 pad_274[0x8];
    /* 0x27C */ f32 distance;
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ void *unk_2A0;
    /* 0x2A4 */ s16 unk_2A4;
    /* 0x2A6 */ s16 timer_2A6;
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ s32 brake;
    /* 0x2B0 */ s16 allow_mode;
    /* 0x2B2 */ s16 unk_2B2;
    /* 0x2B4 */ s16 unk_2B4;
    /* 0x2B6 */ s16 initial_index;
    /* 0x2B8 */ u8 pad_2B8[0x6];
    /* 0x2BE */ s16 slot;
    /* 0x2C0 */ f32 saved_node[4];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ u8 pad_2F0[0x10];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ u8 pad_310[0x10];
    /* 0x320 */ Moby *target;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ s16 unk_326;
    /* 0x328 */ void *unk_328;
    /* 0x32C */ void *unk_32C;
    /* 0x330 */ f32 start_pos[4];
    /* 0x340 */ f32 target_pos[4];
    /* 0x350 */ u8 pad_350[0x21];
    /* 0x371 */ u8 unk_371;
    /* 0x372 */ u8 pad_372[0x3E];
    /* 0x3B0 */ f32 unk_3B0;
    /* 0x3B4 */ s32 sound;
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ s16 unk_3BC;
    /* 0x3BE */ s16 unk_3BE;
} DamoselEnemy2Vars;

typedef char DamoselEnemy2VarsSizeCheck[(sizeof(DamoselEnemy2Vars) == 0x3C0) ? 1 : -1];

#endif /* PVARS_DAMOSEL_ENEMY2_H */
