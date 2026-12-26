#ifndef PVARS_MOTHERSHIP_H
#define PVARS_MOTHERSHIP_H

#include "structs/moby_blocks.h"

/*
 * Class 3967 (MOBY_CLASS_MOTHERSHIP_BOSS_PART).
 * Its update: mothership_boss_part_update.
 */
typedef struct MothershipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ BreakableParts parts;
    /* 0x224 */ u8 pad_224[0xCC];
    /* 0x2F0 */ s16 unk_2F0;
    /* 0x2F2 */ s16 unk_2F2;
    /* 0x2F4 */ s16 unk_2F4;
    /* 0x2F6 */ u8 pad_2F6[0x2];
    /* 0x2F8 */ s16 unk_2F8;
    /* 0x2FA */ s16 boss_hud_stat;
    /* 0x2FC */ s16 unk_2FC;
    /* 0x2FE */ s16 unk_2FE;
    /* 0x300 */ f32 damage;
    /* 0x304 */ f32 shot_damage;
    /* 0x308 */ u8 pad_308[0x2C];
    /* 0x334 */ s16 blink_level_334;
    /* 0x336 */ s16 blink_level_336;
    /* 0x338 */ u8 pad_338[0x2];
    /* 0x33A */ s16 unk_33A;
    /* 0x33C */ s16 unk_33C;
    /* 0x33E */ u8 pad_33E[0x42];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ u8 pad_384[0xC];
    /* 0x390 */ s16 mode;
    /* 0x392 */ s16 unk_392;
    /* 0x394 */ s16 unk_394;
    /* 0x396 */ s16 unk_396;
    /* 0x398 */ u8 pad_398[0x6];
    /* 0x39E */ s16 unk_39E;
    /* 0x3A0 */ f32 unk_3A0[4];
    /* 0x3B0 */ u8 pad_3B0[0x20];
    /* 0x3D0 */ f32 unk_3D0[4];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ f32 unk_3F0[4];
    /* 0x400 */ void *unk_400;
    /* 0x404 */ u8 unk_404;
    /* 0x405 */ u8 unk_405;
    /* 0x406 */ s16 unk_406;
    /* 0x408 */ u8 pad_408[0x8];
    /* 0x410 */ f32 unk_410[4];
    /* 0x420 */ u8 pad_420[0x11];
    /* 0x431 */ u8 unk_431;
    /* 0x432 */ u8 pad_432[0x3F];
    /* 0x471 */ u8 unk_471;
    /* 0x472 */ u8 pad_472[0x1];
    /* 0x473 */ u8 unk_473;
    /* 0x474 */ u8 pad_474[0x8];
    /* 0x47C */ f32 unk_47C;
    /* 0x480 */ f32 unk_480[4];
    /* 0x490 */ f32 active_fade_490;
    /* 0x494 */ f32 active_fade_494;
    /* 0x498 */ f32 active_fade_498;
    /* 0x49C */ f32 unk_49C;
    /* 0x4A0 */ f32 unk_4A0[4];
    /* 0x4B0 */ u8 pad_4B0[0x1];
    /* 0x4B1 */ u8 unk_4B1;
    /* 0x4B2 */ u8 pad_4B2[0xBE];
    /* 0x570 */ f32 unk_570;
    /* 0x574 */ u8 pad_574[0x4];
    /* 0x578 */ f32 unk_578;
    /* 0x57C */ f32 speed;
    /* 0x580 */ u8 pad_580[0x8];
    /* 0x588 */ f32 height_offset;
    /* 0x58C */ s32 unk_58C;
    /* 0x590 */ s32 unk_590;
    /* 0x594 */ s32 unk_594;
    /* 0x598 */ s32 timer_598;
    /* 0x59C */ s32 unk_59C;
    /* 0x5A0 */ u8 pad_5A0[0xC];
    /* 0x5AC */ s32 unk_5AC;
    /* 0x5B0 */ s32 unk_5B0;
    /* 0x5B4 */ u8 pad_5B4[0x4];
    /* 0x5B8 */ f32 unk_5B8;
    /* 0x5BC */ u8 pad_5BC[0x4];
    /* 0x5C0 */ f32 unk_5C0;
    /* 0x5C4 */ s32 timer_5C4;
    /* 0x5C8 */ f32 unk_5C8;
    /* 0x5CC */ s32 unk_5CC;
    /* 0x5D0 */ f32 unk_5D0;
    /* 0x5D4 */ f32 unk_5D4;
    /* 0x5D8 */ s32 unk_5D8;
    /* 0x5DC */ s32 unk_5DC;
    /* 0x5E0 */ u8 pad_5E0[0x10];
    /* 0x5F0 */ s32 unk_5F0;
    /* 0x5F4 */ u8 pad_5F4[0x10];
    /* 0x604 */ s32 unk_604;
    /* 0x608 */ u8 pad_608[0x4];
    /* 0x60C */ s32 unk_60C;
    /* 0x610 */ u8 pad_610[0x20];
} MothershipVars;

typedef char MothershipVarsSizeCheck[(sizeof(MothershipVars) == 0x630) ? 1 : -1];

#endif /* PVARS_MOTHERSHIP_H */
