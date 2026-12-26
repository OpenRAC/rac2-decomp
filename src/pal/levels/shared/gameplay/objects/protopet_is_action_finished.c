#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ProtopetVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x64];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0x1C];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x20];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x20];
    /* 0x100 */ f32 reach;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x4];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x4];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0x40];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ void *contact;
    /* 0x18C */ u8 pad_18C[0x14];
    /* 0x1A0 */ f32 unk_1A0[4];
    /* 0x1B0 */ u8 pad_1B0[0x40];
    /* 0x1F0 */ f32 point_1F0[4];
    /* 0x200 */ u8 pad_200[0x10];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 point_230[4];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ f32 range;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x4];
    /* 0x258 */ void *unk_258;
    /* 0x25C */ void *group;
    /* 0x260 */ s32 configuration;
    /* 0x264 */ u8 pad_264[0x4];
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ s32 route_26C;
    /* 0x270 */ s32 cuboid_index;
    /* 0x274 */ u8 pad_274[0x4];
    /* 0x278 */ s32 route_278;
    /* 0x27C */ s32 group_id;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 pad_284[0x10];
    /* 0x294 */ s16 unk_294;
    /* 0x296 */ s16 mode;
    /* 0x298 */ s16 unk_298;
    /* 0x29A */ s16 unk_29A;
    /* 0x29C */ s16 reverse;
    /* 0x29E */ s16 unk_29E;
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ s16 unk_2A4;
    /* 0x2A6 */ s16 unk_2A6;
} ProtopetVars;

/* Tells if the object has run out of time or steps. */
int protopet_is_action_finished_pal(Moby *object) {
    int finished;
    ProtopetVars *state;

    finished = 0;
    state = object->pvars;
    if (((unsigned short) (object->state_time) >= 0xC9U) || ((state->unk_294) >= (state->unk_2A4))) {
        finished = 1;
    }
    return finished;
}

