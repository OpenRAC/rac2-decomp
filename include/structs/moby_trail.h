#ifndef STRUCTS_MOBY_TRAIL_H
#define STRUCTS_MOBY_TRAIL_H

#include "common.h"

struct Moby;

/*
 * Copies of a moby that follow it (as MobyTrail of RAC1, which has no copy_blend).
 * start_moby_trail sets the source, add_moby_trail_copy adds a copy, update_moby_trail keeps the
 * last 8 places of the source and puts each copy where the source was delay - 1 frames ago, and
 * end_moby_trail removes the copies.
 */
typedef struct MobyTrail {
    /* 0x000 */ f32 pos[8][4]; /* ring: where the source was */
    /* 0x080 */ f32 rot[8][4];
    /* 0x100 */ s32 copy_fade[4]; /* the alpha each copy began with */
    /* 0x110 */ s32 delay[4]; /* 1: where the source is now, 8: where it was 7 frames ago */
    /* 0x120 */ struct Moby *copies[4];
    /* 0x130 */ f32 copy_blend[4]; /* moves the copy away from the source by this part of the distance */
    /* 0x140 */ s16 head; /* next place in the rings */
    /* 0x142 */ s16 count; /* how many places are filled, 8 at most */
    /* 0x144 */ struct Moby *source;
    /* 0x148 */ s32 copy_count; /* 4 at most */
    /* 0x14C */ s32 active;
} MobyTrail;

#endif
