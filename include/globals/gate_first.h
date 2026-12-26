#ifndef GLOBALS_GATE_FIRST_H
#define GLOBALS_GATE_FIRST_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_gate_first, g_gate_second: from uses. */
typedef struct GateFirst {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ VecQuad unk_010;
    /* 0x020 */ u8 pad_020[0x10];
    /* 0x030 */ u8 opacity;
    /* 0x031 */ u8 pad_031[0x1];
    /* 0x032 */ u16 draw_flags;
    /* 0x034 */ u16 flags;
    /* 0x036 */ u8 pad_036[0x32];
    /* 0x068 */ void *state;
    /* 0x06C */ u8 pad_06C[0x3E];
    /* 0x0AA */ s16 class_id;
    /* 0x0AC */ u8 pad_0AC[0x14];
    /* 0x0C0 */ VecQuad unk_0C0;
    /* 0x0D0 */ VecQuad unk_0D0;
    /* 0x0E0 */ VecQuad unk_0E0;
} GateFirst;

#endif
