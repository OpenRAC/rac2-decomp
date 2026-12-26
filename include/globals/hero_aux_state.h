#ifndef GLOBALS_HERO_AUX_STATE_H
#define GLOBALS_HERO_AUX_STATE_H
#include "common.h"

/* The record of g_camera_l09_state: hero-like struct block. */
typedef struct HeroAuxState {
    /* 0x000 */ u8 pad_000[0x148];
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 pad_14C[0x2B4];
    /* 0x400 */ s32 unk_400;
} HeroAuxState;

#endif
