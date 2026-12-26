#ifndef PVARS_RIVET_BOT_H
#define PVARS_RIVET_BOT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct RivetBotVars {
    /* 0x00 */ u8 pad_00[0x1A8];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x64];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 pad_214[0x4];
    /* 0x218 */ f32 unk_218;
    /* 0x21C */ u8 pad_21C[0x114];
    /* 0x330 */ s16 unk_330;
    /* 0x332 */ u8 pad_332[0x4];
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ u8 pad_338[0x8];
    /* 0x340 */ f32 unk_340;
    /* 0x344 */ u8 pad_344[0xC];
    /* 0x350 */ s32 slot;
} RivetBotVars;

#endif /* PVARS_RIVET_BOT_H */
