#ifndef PVARS_MAKTAR_NEBULA_ARENA_H
#define PVARS_MAKTAR_NEBULA_ARENA_H

#include "common.h"

/*
 * Class 2905.
 * Its update: UpdateArenaController.
 */
typedef struct MaktarNebulaArenaVars {
    /* 0x000 */ u8 pad_000[0x40];
    /* 0x040 */ s32 unk_040;
    /* 0x044 */ u8 pad_044[0xC];
    /* 0x050 */ s32 unk_050;
    /* 0x054 */ s32 unk_054;
    /* 0x058 */ s32 unk_058;
    /* 0x05C */ s32 unk_05C;
    /* 0x060 */ s32 alive_count;
    /* 0x064 */ f32 health_sum;
    /* 0x068 */ f32 unk_068;
    /* 0x06C */ f32 unk_06C;
    /* 0x070 */ u8 pad_070[0x4];
    /* 0x074 */ s32 unk_074;
    /* 0x078 */ s32 unk_078;
    /* 0x07C */ s32 unk_07C;
    /* 0x080 */ s32 unk_080;
    /* 0x084 */ u8 pad_084[0x4];
    /* 0x088 */ u32 unk_088;
    /* 0x08C */ u8 pad_08C[0x4];
    /* 0x090 */ s32 unk_090;
    /* 0x094 */ s32 unk_094;
    /* 0x098 */ s32 unk_098;
    /* 0x09C */ s32 unk_09C;
    /* 0x0A0 */ s32 unk_0A0;
    /* 0x0A4 */ s32 unk_0A4;
    /* 0x0A8 */ u8 pad_0A8[0x18];
    /* 0x0C0 */ void *unk_0C0;
    /* 0x0C4 */ u8 pad_0C4[0xC];
    /* 0x0D0 */ s32 boss;
    /* 0x0D4 */ u8 pad_0D4[0x4];
    /* 0x0D8 */ s32 unk_0D8;
    /* 0x0DC */ u8 pad_0DC[0x8];
    /* 0x0E4 */ s32 unk_0E4;
    /* 0x0E8 */ f32 time_total;
    /* 0x0EC */ s32 unk_0EC;
    /* 0x0F0 */ u8 pad_0F0[0x10];
    /* 0x100 */ s32 timer_100;
    /* 0x104 */ u8 pad_104[0xC];
    /* 0x110 */ s32 score;
    /* 0x114 */ u8 pad_114[0x4];
    /* 0x118 */ s16 unk_118;
    /* 0x11A */ s16 timer_11A;
    /* 0x11C */ s16 unwrapped_index;
    /* 0x11E */ u16 reload_time;
    /* 0x120 */ s16 unk_120;
    /* 0x122 */ s16 unk_122;
    /* 0x124 */ u8 pad_124[0x2];
    /* 0x126 */ s16 unk_126;
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ u8 pad_12A[0xCA];
    /* 0x1F4 */ s16 unk_1F4;
    /* 0x1F6 */ s16 unk_1F6;
    /* 0x1F8 */ u8 pad_1F8[0x8];
    /* 0x200 */ s16 unk_200;
    /* 0x202 */ s16 unk_202;
    /* 0x204 */ u8 pad_204[0x12];
    /* 0x216 */ s16 unk_216;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ u8 pad_21A[0xA];
    /* 0x224 */ s32 request_key;
    /* 0x228 */ u8 pad_228[0x4];
    /* 0x22C */ s32 request;
    /* 0x230 */ u8 pad_230[0x10];
} MaktarNebulaArenaVars;

typedef char MaktarNebulaArenaVarsSizeCheck[(sizeof(MaktarNebulaArenaVars) == 0x240) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_ARENA_H */
