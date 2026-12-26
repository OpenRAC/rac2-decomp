#ifndef PVARS_JOBA_ARENA_H
#define PVARS_JOBA_ARENA_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaArenaVars {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x3C];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u32 unk_118;
    /* 0x11C */ u32 unk_11C;
    /* 0x120 */ u8 pad_120[0x20];
    /* 0x140 */ s32 active;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ u8 pad_150[0x8];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 pad_160[0x4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 pad_16C[0x4];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad_174[0xC];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ void *unk_184;
    /* 0x188 */ u8 pad_188[0x4];
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ u8 pad_190[0xC];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 pad_1A0[0x1C];
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 pad_1C0[0x4];
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ u8 pad_1C8[0x18];
    /* 0x1E0 */ s32 score;
    /* 0x1E4 */ u8 pad_1E4[0x4];
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ u8 pad_1EA[0x2];
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ s16 timer;
    /* 0x1F0 */ s16 unk_1F0;
    /* 0x1F2 */ s16 unk_1F2;
    /* 0x1F4 */ u8 pad_1F4[0xC];
    /* 0x200 */ u16 unk_200;
    /* 0x202 */ u8 pad_202[0xF2];
    /* 0x2F4 */ void *request_key;
    /* 0x2F8 */ u8 pad_2F8[0x4];
    /* 0x2FC */ void *request;
} JobaArenaVars;

#endif /* PVARS_JOBA_ARENA_H */
