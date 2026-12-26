#ifndef STRUCTS_HERO_IDLE_FIDGET_H
#define STRUCTS_HERO_IDLE_FIDGET_H
#include "common.h"

/* Something the hero does after standing still for a while. RAC1's names. */
typedef struct HeroIdleFidget {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 is_state; /* 1: a hero state of its own, 0: only an animation */
    /* 0x48 */ s32 anim;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ s32 item_id; /* only with this item in hand, -1: any */
    /* 0x54 */ u8 pad_54[0x4];
    /* 0x58 */ f32 interval; /* seconds between two of them, on average; 0: never */
    /* 0x5C */ f32 wait; /* seconds before it can come again */
    /* 0x60 */ s32 wait_timer; /* the same, counted down in frames */
    /* 0x64 */ u8 pad_64[0xC];
} HeroIdleFidget;

#endif
