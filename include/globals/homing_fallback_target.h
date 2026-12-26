#ifndef GLOBALS_HOMING_FALLBACK_TARGET_H
#define GLOBALS_HOMING_FALLBACK_TARGET_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_homing_fallback_target. */
typedef struct HomingFallbackTarget {
    /* 0x000 */ u8 unk_000[16];
    /* 0x010 */ VecQuad position;
    /* 0x020 */ u8 unk_020[12];
    /* 0x02C */ f32 scale;
    /* 0x030 */ u8 unk_030;
    /* 0x031 */ u8 in_view;
    /* 0x032 */ u16 unk_032;
    /* 0x034 */ u16 flags;
    /* 0x036 */ u8 unk_036[50];
    /* 0x068 */ void *unk_068;
    /* 0x06C */ u8 unk_6_C[80];
    /* 0x0BC */ u8 unk_BC;
    /* 0x0BD */ u8 unk_BD[3];
    /* 0x0C0 */ VecQuad rot_rows[3];
} HomingFallbackTarget;

#endif
