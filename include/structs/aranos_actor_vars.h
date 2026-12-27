#ifndef STRUCTS_ARANOS_ACTOR_VARS_H
#define STRUCTS_ARANOS_ACTOR_VARS_H

#include "common.h"
#include "structs/moby_blocks.h"

/* Parts of the private data of the actors on Aranos. */

typedef struct AranosActorPlayVars {
    /* 0x000 */ u8 pad_000[0x700];
    /* 0x700 */ f32 point[4];
    /* 0x710 */ u8 pad_710[0x30];
    /* 0x740 */ f32 unk_740;
    /* 0x744 */ f32 unk_744;
    /* 0x748 */ u8 pad_748[0x20];
    /* 0x768 */ f32 unk_768;
    /* 0x76C */ u8 pad_76C[0xA];
    /* 0x776 */ s16 unk_776;
    /* 0x778 */ u8 pad_778[0x2];
    /* 0x77A */ s16 unk_77A;
} AranosActorPlayVars;
/* The private data of the object, as far as this file uses it. */
typedef struct AranosActorRestartVars {
    /* 0x000 */ u8 pad_000[0x50];
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ u8 pad_060[0x5A0];
    /* 0x600 */ JointTurn turn_a;
    /* 0x680 */ JointTurn turn_b;
    /* 0x700 */ u8 pad_700[0x76];
    /* 0x776 */ u16 unk_776;
    /* 0x778 */ u16 unk_778;
    /* 0x77A */ u16 unk_77A;
} AranosActorRestartVars;

#endif
