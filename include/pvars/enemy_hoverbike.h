#ifndef PVARS_ENEMY_HOVERBIKE_H
#define PVARS_ENEMY_HOVERBIKE_H

#include "structs/moby_blocks.h"

/*
 * Class 2861 (MOBY_CLASS_ENEMY_HOVERBIKE).
 * Its update: enemy_hoverbike_update.
 */
typedef struct EnemyHoverbikeVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x4];
    /* 0x054 */ s32 unk_054;
    /* 0x058 */ u8 pad_058[0x4];
    /* 0x05C */ s32 unk_05C;
    /* 0x060 */ u8 pad_060[0xC];
    /* 0x06C */ s32 unk_06C;
    /* 0x070 */ u8 pad_070[0x10];
    /* 0x080 */ s32 group;
    /* 0x084 */ u8 pad_084[0x8];
    /* 0x08C */ Moby *child;
    /* 0x090 */ f32 radius;
    /* 0x094 */ f32 height;
    /* 0x098 */ f32 unk_098;
    /* 0x09C */ s32 unk_09C;
    /* 0x0A0 */ u8 pad_0A0[0x1];
    /* 0x0A1 */ u8 unk_0A1;
    /* 0x0A2 */ u8 unk_0A2;
    /* 0x0A3 */ u8 pad_0A3[0x1];
    /* 0x0A4 */ u8 unk_0A4;
    /* 0x0A5 */ u8 unk_0A5;
    /* 0x0A6 */ u16 unk_0A6;
    /* 0x0A8 */ f32 target_distance;
    /* 0x0AC */ u8 pad_0AC[0x4];
    /* 0x0B0 */ f32 unk_0B0[4];
    /* 0x0C0 */ f32 unk_0C0[4];
    /* 0x0D0 */ f32 unk_0D0[4];
    /* 0x0E0 */ f32 unk_0E0[4];
    /* 0x0F0 */ f32 unk_0F0[4];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ void *route;
    /* 0x114 */ s32 old_index;
    /* 0x118 */ u8 pad_118[0x4];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ s32 anim_id;
    /* 0x124 */ s32 anim_frame;
    /* 0x128 */ u8 pad_128[0x8];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 cap;
    /* 0x138 */ f32 speed_138;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ s16 unk_142;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 sink;
    /* 0x158 */ u8 pad_158[0x8];
    /* 0x160 */ s32 mode;
    /* 0x164 */ Moby *target;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ s16 hit_side;
    /* 0x17E */ s16 unk_17E;
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x24];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0x10];
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ u8 pad_1D8[0xC];
    /* 0x1E4 */ f32 unk_1E4;
    /* 0x1E8 */ f32 unk_1E8;
    /* 0x1EC */ u8 pad_1EC[0x4];
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ f32 target_roll;
    /* 0x1F8 */ f32 rate_scale;
    /* 0x1FC */ u8 pad_1FC[0x4];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ u8 pad_230[0x10];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 pad_250[0x60];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 pad_2C4[0xC];
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 speed_2D4;
    /* 0x2D8 */ u8 pad_2D8[0x8];
} EnemyHoverbikeVars;

typedef char EnemyHoverbikeVarsSizeCheck[(sizeof(EnemyHoverbikeVars) == 0x2E0) ? 1 : -1];

#endif /* PVARS_ENEMY_HOVERBIKE_H */
