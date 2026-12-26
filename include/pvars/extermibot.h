#ifndef PVARS_EXTERMIBOT_H
#define PVARS_EXTERMIBOT_H

#include "structs/moby_blocks.h"

/*
 * Class 3850 (MOBY_CLASS_EXTERMIBOT_LEGS).
 * Its update: extermibot_update_subsystems.
 */
typedef struct ExtermibotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x400];
    /* 0x610 */ f32 unk_610[4];
    /* 0x620 */ f32 unk_620[4];
    /* 0x630 */ u8 pad_630[0x80];
    /* 0x6B0 */ f32 unk_6B0[4];
    /* 0x6C0 */ f32 unk_6C0[4];
    /* 0x6D0 */ u8 pad_6D0[0x80];
    /* 0x750 */ f32 target_750[4];
    /* 0x760 */ f32 unk_760[4];
    /* 0x770 */ f32 unk_770[4];
    /* 0x780 */ s32 unk_780;
    /* 0x784 */ u8 pad_784[0xC];
    /* 0x790 */ s32 unk_790;
    /* 0x794 */ f32 range;
    /* 0x798 */ s32 unk_798;
    /* 0x79C */ s32 unk_79C;
    /* 0x7A0 */ f32 unk_7A0;
    /* 0x7A4 */ f32 unk_7A4;
    /* 0x7A8 */ s32 timer_7A8;
    /* 0x7AC */ s32 timer_7AC;
    /* 0x7B0 */ u8 pad_7B0[0x4];
    /* 0x7B4 */ s32 unk_7B4;
    /* 0x7B8 */ void *nearest;
    /* 0x7BC */ Moby *target_7BC;
    /* 0x7C0 */ Moby *target_7C0;
    /* 0x7C4 */ Moby *child_7C4;
    /* 0x7C8 */ Moby *child_7C8;
    /* 0x7CC */ u8 pad_7CC[0x4];
    /* 0x7D0 */ s32 unk_7D0;
    /* 0x7D4 */ s32 unk_7D4;
    /* 0x7D8 */ u8 pad_7D8[0x4];
    /* 0x7DC */ f32 heading;
    /* 0x7E0 */ f32 unk_7E0;
    /* 0x7E4 */ void *attached;
    /* 0x7E8 */ f32 unk_7E8;
    /* 0x7EC */ void *unk_7EC;
    /* 0x7F0 */ s32 voice_slot;
    /* 0x7F4 */ s16 unk_7F4;
    /* 0x7F6 */ u16 unk_7F6;
    /* 0x7F8 */ s16 unk_7F8;
    /* 0x7FA */ u16 unk_7FA;
    /* 0x7FC */ s16 unk_7FC;
    /* 0x7FE */ u8 pad_7FE[0x2];
    /* 0x800 */ f32 unk_800;
    /* 0x804 */ s16 unk_804;
    /* 0x806 */ s16 unk_806;
    /* 0x808 */ s16 unk_808;
    /* 0x80A */ s16 timer_80A;
    /* 0x80C */ s16 unk_80C;
    /* 0x80E */ s16 unk_80E;
    /* 0x810 */ u8 pad_810[0x80];
} ExtermibotVars;

typedef char ExtermibotVarsSizeCheck[(sizeof(ExtermibotVars) == 0x890) ? 1 : -1];

#endif /* PVARS_EXTERMIBOT_H */
