#ifndef PVARS_ENDAKO_BOSS_H
#define PVARS_ENDAKO_BOSS_H

#include "structs/moby_blocks.h"

/*
 * Class 3210.
 * Its update: endako_boss_update.
 */
typedef struct EndakoBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ u8 pad_070[0x18];
    /* 0x088 */ s32 unk_088;
    /* 0x08C */ u8 pad_08C[0x8];
    /* 0x094 */ s32 cuboid_index;
    /* 0x098 */ u8 pad_098[0xC];
    /* 0x0A4 */ s32 unk_0A4;
    /* 0x0A8 */ s32 unk_0A8;
    /* 0x0AC */ s32 unk_0AC;
    /* 0x0B0 */ s32 request_key_B0;
    /* 0x0B4 */ s32 request_key_B4;
    /* 0x0B8 */ s32 request;
    /* 0x0BC */ u8 pad_0BC[0x10];
    /* 0x0CC */ f32 unk_0CC;
    /* 0x0D0 */ u8 pad_0D0[0x1];
    /* 0x0D1 */ u8 unk_0D1;
    /* 0x0D2 */ u8 pad_0D2[0x86];
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ u8 pad_15C[0x1C];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x5C];
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ u8 pad_1DC[0x1C];
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x7C];
    /* 0x278 */ f32 unk_278;
    /* 0x27C */ u8 pad_27C[0x14];
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ u8 pad_2B0[0x8];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ void *unk_2C4;
    /* 0x2C8 */ void *camera_override;
    /* 0x2CC */ void *path;
    /* 0x2D0 */ f32 blend;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 timer_2E0;
    /* 0x2E4 */ u32 timer_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ f32 unk_2F0;
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ u8 unk_308;
    /* 0x309 */ u8 unk_309;
    /* 0x30A */ u8 unk_30A;
    /* 0x30B */ u8 unk_30B;
    /* 0x30C */ u8 pad_30C[0x14];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 pad_324[0xC];
    /* 0x330 */ s32 side;
    /* 0x334 */ u8 pad_334[0x4];
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ s32 timer_33C;
    /* 0x340 */ u8 pad_340[0x7C];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ s16 unk_3C0;
    /* 0x3C2 */ s16 unk_3C2;
    /* 0x3C4 */ u8 pad_3C4[0x8];
    /* 0x3CC */ s32 sound;
    /* 0x3D0 */ u8 pad_3D0[0x38];
    /* 0x408 */ s32 unk_408;
    /* 0x40C */ s32 slot_index;
    /* 0x410 */ u16 unk_410;
    /* 0x412 */ u8 pad_412[0x1];
    /* 0x413 */ u8 unk_413;
    /* 0x414 */ u8 pad_414[0x6];
    /* 0x41A */ u8 unk_41A;
    /* 0x41B */ u8 pad_41B[0x2];
    /* 0x41D */ u8 unk_41D;
    /* 0x41E */ u8 pad_41E[0x2];
} EndakoBossVars;

typedef char EndakoBossVarsSizeCheck[(sizeof(EndakoBossVars) == 0x420) ? 1 : -1];

#endif /* PVARS_ENDAKO_BOSS_H */
