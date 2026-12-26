#ifndef PVARS_GRULCH_H
#define PVARS_GRULCH_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct GrulchVars {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 pad_9A[0xA6];
    /* 0x140 */ s32 frames;
    /* 0x144 */ f32 frame;
    /* 0x148 */ u8 pad_148[0x288];
    /* 0x3D0 */ f32 unk_3D0[4];
    /* 0x3E0 */ f32 target_3E0[4];
    /* 0x3F0 */ u8 pad_3F0[0x8];
    /* 0x3F8 */ f32 unk_3F8;
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ s16 timer_400;
    /* 0x402 */ u8 pad_402[0x2];
    /* 0x404 */ s16 unk_404;
    /* 0x406 */ s16 unk_406;
    /* 0x408 */ void *target_408;
    /* 0x40C */ f32 unk_40C;
    /* 0x410 */ u8 pad_410[0x4];
    /* 0x414 */ f32 angle;
    /* 0x418 */ s32 timer_418;
    /* 0x41C */ u8 pad_41C[0x4];
    /* 0x420 */ s32 unk_420;
    /* 0x424 */ f32 unk_424;
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ f32 unk_430;
    /* 0x434 */ u8 pad_434[0xC];
    /* 0x440 */ s32 timer_440;
    /* 0x444 */ s32 unk_444;
    /* 0x448 */ s32 unk_448;
    /* 0x44C */ u8 pad_44C[0x4];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ s32 unk_454;
} GrulchVars;

#endif /* PVARS_GRULCH_H */
