#ifndef GLOBALS_HERO_STATE_FIELDS_H
#define GLOBALS_HERO_STATE_FIELDS_H
#include "common.h"

/* The record of g_hero_state_fields. */
typedef struct HeroStateFields {
    /* 0x000 */ u8 pad_000[0x1B8];
    /* 0x1B8 */ s32 f1_b8;
    /* 0x1BC */ u8 pad_1BC[0x66];
    /* 0x222 */ s16 unk_222;
    /* 0x224 */ u8 pad_224[0xA08];
    /* 0xC2C */ s32 f_c2_c;
    /* 0xC30 */ u8 pad_C30[0x86D];
    /* 0x149D */ u8 b149_d;
    /* 0x149E */ u8 pad_149E[0xDF2];
    /* 0x2290 */ u8 *unk_2290;
    /* 0x2294 */ s32 unk_2294;
    /* 0x2298 */ u8 pad_2298[0x20];
    /* 0x22B8 */ u8 b22_b8;
    /* 0x22B9 */ u8 pad_22B9[0x2];
    /* 0x22BB */ u8 b22_bb;
    /* 0x22BC */ u8 pad_22BC[0x3];
    /* 0x22BF */ u8 b22_bf;
    /* 0x22C0 */ u8 pad_22C0[0x22C];
    /* 0x24EC */ s16 s24_ec;
} HeroStateFields;

#endif
