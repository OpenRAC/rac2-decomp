#ifndef GLOBALS_OBJECT_TABLE_BASE_H
#define GLOBALS_OBJECT_TABLE_BASE_H
#include "common.h"

/* One entry of g_moby_pool_start_l13: indexed by shift 8. */
typedef struct ObjectTableBase {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ f32 position[4];
    /* 0x020 */ u8 mode;
    /* 0x021 */ u8 pad_021[0x47];
    /* 0x068 */ void *state;
    /* 0x06C */ u8 pad_06C[0x84];
    /* 0x0F0 */ s8 unk_0F0[8];
    /* 0x0F8 */ f32 unk_0F8;
    /* 0x0FC */ u8 pad_0FC[0x4];
} ObjectTableBase;

#endif
