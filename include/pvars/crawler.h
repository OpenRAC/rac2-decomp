#ifndef PVARS_CRAWLER_H
#define PVARS_CRAWLER_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct CrawlerVars {
    /* 0x00 */ u8 pad_00[0x254];
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 pad_258[0x188];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ f32 point[4];
    /* 0x400 */ u8 pad_400[0x4];
    /* 0x404 */ s32 handle;
    /* 0x408 */ u8 pad_408[0x20];
    /* 0x428 */ s32 shape_index;
    /* 0x42C */ u8 pad_42C[0x20];
    /* 0x44C */ s32 unk_44C;
    /* 0x450 */ u8 pad_450[0x18];
    /* 0x468 */ s32 unk_468;
} CrawlerVars;

#endif /* PVARS_CRAWLER_H */
