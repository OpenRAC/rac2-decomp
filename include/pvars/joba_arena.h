#ifndef PVARS_JOBA_ARENA_H
#define PVARS_JOBA_ARENA_H

#include "structs/moby_blocks.h"

/*
 * Class 3466.
 * Its update: arena_controller_update.
 */
typedef struct JobaArenaVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x70];
    /* 0x0C0 */ s32 unk_0C0;
    /* 0x0C4 */ u8 pad_0C4[0xC];
    /* 0x0D0 */ s32 unk_0D0;
    /* 0x0D4 */ f32 unk_0D4;
    /* 0x0D8 */ u8 pad_0D8[0x28];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 pad_120[0x20];
    /* 0x140 */ s32 active;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ u8 pad_150[0x8];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0x4];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 pad_16C[0x4];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad_174[0xC];
    /* 0x180 */ s32 target;
    /* 0x184 */ void *unk_184;
    /* 0x188 */ u8 pad_188[0x4];
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s32 counter;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 pad_1A0[0x10];
    /* 0x1B0 */ s32 timer_1B0;
    /* 0x1B4 */ u8 pad_1B4[0x4];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ f32 previous;
    /* 0x1C0 */ u8 pad_1C0[0x8];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ u8 pad_1D4[0xC];
    /* 0x1E0 */ s32 score;
    /* 0x1E4 */ s32 unk_1E4;
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ s16 timer_1EA;
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ s16 timer_1EE;
    /* 0x1F0 */ s16 unk_1F0;
    /* 0x1F2 */ s16 unk_1F2;
    /* 0x1F4 */ u8 pad_1F4[0x2];
    /* 0x1F6 */ s16 unk_1F6;
    /* 0x1F8 */ s16 unk_1F8;
    /* 0x1FA */ s16 unk_1FA;
    /* 0x1FC */ u8 pad_1FC[0x4];
    /* 0x200 */ u16 unk_200;
    /* 0x202 */ u8 pad_202[0xAE];
    /* 0x2B0 */ s16 unk_2B0;
    /* 0x2B2 */ s16 unk_2B2;
    /* 0x2B4 */ u8 pad_2B4[0xA];
    /* 0x2BE */ s16 unk_2BE;
    /* 0x2C0 */ s16 unk_2C0;
    /* 0x2C2 */ u8 pad_2C2[0xE];
    /* 0x2D0 */ s16 unk_2D0;
    /* 0x2D2 */ u8 pad_2D2[0x22];
    /* 0x2F4 */ void *request_key;
    /* 0x2F8 */ u8 pad_2F8[0x4];
    /* 0x2FC */ void *request;
    /* 0x300 */ u8 pad_300[0x10];
} JobaArenaVars;

typedef char JobaArenaVarsSizeCheck[(sizeof(JobaArenaVars) == 0x310) ? 1 : -1];

#endif /* PVARS_JOBA_ARENA_H */
