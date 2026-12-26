#ifndef PVARS_GORN_GROUP_H
#define PVARS_GORN_GROUP_H

#include "common.h"

/*
 * Class 4729.
 * Its update: gorn_group_aim_update.
 */
typedef struct GornGroupVars {
    /* 0x000 */ s32 best_group;
    /* 0x004 */ s32 moby_group;
    /* 0x008 */ s32 shrub_group;
    /* 0x00C */ f32 wobble;
    /* 0x010 */ u8 pad_010[0xC];
    /* 0x01C */ f32 angle;
    /* 0x020 */ u8 pad_020[0x8];
    /* 0x028 */ f32 amplitude;
    /* 0x02C */ f32 wobble_width;
    /* 0x030 */ u8 pad_030[0x8];
    /* 0x038 */ f32 spin_speed;
    /* 0x03C */ f32 turn_b;
    /* 0x040 */ u8 record[0x40];
    /* 0x080 */ u8 pad_080[0xA];
    /* 0x08A */ u8 is_locked;
    /* 0x08B */ u8 pad_08B[0x2];
    /* 0x08D */ u8 unk_08D;
    /* 0x08E */ u8 pad_08E[0x5FA];
    /* 0x688 */ f32 spin;
    /* 0x68C */ u8 pad_68C[0x1C];
    /* 0x6A8 */ f32 spin_2;
    /* 0x6AC */ u8 pad_6AC[0x14];
} GornGroupVars;

typedef char GornGroupVarsSizeCheck[(sizeof(GornGroupVars) == 0x6C0) ? 1 : -1];

#endif /* PVARS_GORN_GROUP_H */
