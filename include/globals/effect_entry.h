#ifndef GLOBALS_EFFECT_ENTRY_H
#define GLOBALS_EFFECT_ENTRY_H
#include "common.h"

/* One entry of g_effect_records: 24 records 0xB0 bytes. */
typedef struct EffectEntry {
    /* 0x000 */ f32 start_bend[4]; /* how the curve leaves its start */
    /* 0x010 */ f32 end_bend[4];
    /* 0x020 */ f32 start[4]; /* follows the owner */
    /* 0x030 */ f32 point[4]; /* between start and end */
    /* 0x040 */ f32 end[4];
    /* 0x050 */ f32 start_angle[3];
    /* 0x05C */ f32 start_turn[3];
    /* 0x068 */ f32 start_size[3];
    /* 0x074 */ f32 end_angle[3];
    /* 0x080 */ f32 end_turn[3];
    /* 0x08C */ f32 end_size[3];
    /* 0x098 */ s32 timer;
    /* 0x09C */ char *owner;
    /* 0x0A0 */ s32 active;
    /* 0x0A4 */ u8 pad_0A4[0x4];
    /* 0x0A8 */ s32 dying;
    /* 0x0AC */ u8 pad_0AC[0x4];
} EffectEntry;

#endif
