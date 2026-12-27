#ifndef GLOBALS_BLAST_ENTRY_H
#define GLOBALS_BLAST_ENTRY_H
#include "common.h"

/* One entry of g_blast_pool_l00: aligned memory. */
typedef struct BlastEntry {
    /* 0x000 */ f32 position[4];
    /* 0x010 */ f32 direction[4];
    /* 0x020 */ f32 unk_020;
    /* 0x024 */ f32 speed;
    /* 0x028 */ f32 spin_start;
    /* 0x02C */ f32 spin;
    /* 0x030 */ f32 spin_end;
    /* 0x034 */ f32 angle;
    /* 0x038 */ f32 camera_speed_start;
    /* 0x03C */ f32 camera_speed;
    /* 0x040 */ f32 camera_speed_end;
    /* 0x044 */ f32 size_start;
    /* 0x048 */ f32 size;
    /* 0x04C */ f32 size_end;
    /* 0x050 */ s32 unk_050;
    /* 0x054 */ s32 timer;
    /* 0x058 */ s32 duration;
    /* 0x05C */ s32 alpha_start;
    /* 0x060 */ s32 alpha;
    /* 0x064 */ s32 color_start;
    /* 0x068 */ s32 color;
    /* 0x06C */ s32 color_end;
    /* 0x070 */ s32 unk_070;
    /* 0x074 */ s32 phase;
    /* 0x078 */ s32 kind;
    /* 0x07C */ void *owner;
} BlastEntry;

#endif
