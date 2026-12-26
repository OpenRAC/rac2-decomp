#ifndef PVARS_YEEDIL_BOSS_H
#define PVARS_YEEDIL_BOSS_H

#include "structs/moby_blocks.h"

/*
 * Class 4576.
 * Its update: yeedil_boss_update.
 */
typedef struct YeedilBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ void *unk_210;
    /* 0x214 */ u8 pad_214[0x4];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ s32 group_21C;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ s32 path_index;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 group_23C;
    /* 0x240 */ s32 group_index;
    /* 0x244 */ s32 group_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ u8 pad_24C[0x4C];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x1C];
    /* 0x2B8 */ f32 angle;
    /* 0x2BC */ u8 pad_2BC[0x1514];
    /* 0x17D0 */ f32 unk_17D0;
    /* 0x17D4 */ f32 offset_y;
    /* 0x17D8 */ s32 unk_17D8;
    /* 0x17DC */ u8 pad_17DC[0x4];
    /* 0x17E0 */ f32 unk_17E0[4];
    /* 0x17F0 */ u8 pad_17F0[0x4];
    /* 0x17F4 */ s32 previous_mode;
    /* 0x17F8 */ s32 choice;
    /* 0x17FC */ void *prey;
    /* 0x1800 */ f32 tilt;
    /* 0x1804 */ f32 unk_1804;
    /* 0x1808 */ s32 unk_1808;
    /* 0x180C */ s32 unk_180C;
    /* 0x1810 */ s32 timer_1810;
    /* 0x1814 */ u8 pad_1814[0x14];
    /* 0x1828 */ f32 unk_1828;
    /* 0x182C */ s32 unk_182C;
    /* 0x1830 */ s32 unk_1830;
    /* 0x1834 */ s32 unk_1834;
    /* 0x1838 */ f32 unk_1838;
    /* 0x183C */ s32 unk_183C;
    /* 0x1840 */ s32 unk_1840;
    /* 0x1844 */ u8 pad_1844[0x4];
    /* 0x1848 */ s32 timer_1848;
    /* 0x184C */ s32 unk_184C;
    /* 0x1850 */ Moby *linked_moby;
    /* 0x1854 */ s32 sound;
    /* 0x1858 */ u8 pad_1858[0x218];
} YeedilBossVars;

typedef char YeedilBossVarsSizeCheck[(sizeof(YeedilBossVars) == 0x1A70) ? 1 : -1];

#endif /* PVARS_YEEDIL_BOSS_H */
