#ifndef STRUCTS_IMPACT_H
#define STRUCTS_IMPACT_H

#include "structs/moby.h"

/*
 * A hit that waits for its moby: Moby.hit_slot is its place in g_impact_queue. Names are
 * rac1-decomp's (include/structs/hit_message.h, GPL-3.0); the offsets are read by RAC2's own code.
 */
typedef struct Impact {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 push[4]; /* which way it pushes */
    /* 0x20 */ Moby *source; /* the moby that sent it (assumed) */
    /* 0x24 */ s32 flags;
    /* 0x28 */ u8 kind;
    /* 0x29 */ u8 strength;
    /* 0x2A */ u16 source_class;
    /* 0x2C */ f32 damage;
    /* 0x30 */ s32 has_push;
    /* 0x34 */ f32 second_damage; /* the same as damage here (assumed) */
    /* 0x38 */ Moby *target; /* the moby it is for */
    /* 0x3C */ s32 unk_3C;
} Impact;

#define IMPACT_COUNT 64

#endif /* STRUCTS_IMPACT_H */
